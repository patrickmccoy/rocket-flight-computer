# rocket-flight-computer

Open-source flight computer framework for model rockets, built on **Zephyr RTOS**. The first release is a **passive flight data logger**: it fuses accelerometer and barometer data to estimate altitude and vertical velocity, detects flight phases (including apogee), and logs everything at high rate for post-flight analysis.

This document is the project overview and the implementation plan for Claude Code. Read `SCOPE.md` first: it defines what may and may not go in this repository.

## 1. Goals for the first release

- Estimate altitude, vertical velocity and accelerometer bias with a Kalman filter (accelerometer drives the prediction, barometer corrects it).
- Detect flight phases reliably: **PAD → BOOST → COAST → APOGEE → DESCENT → LANDED**, with apogee detected within a fraction of a second of the true peak.
- Log a pre-launch ring buffer plus the whole flight at 500-1000 Hz through boost and coast, surviving power loss mid-write.
- Download, decode and plot every flight; compare with an OpenRocket simulation.
- Run the same application on the flight board, on a debugger-equipped Nucleo, on the host (`native_sim`), and in hardware-in-the-loop with the NUCLEO-H723ZG replaying sensor data.

The framework has **no actuator, pyro or deployment outputs**. Recovery is handled by the rocket motor's own ejection charge.

## 2. Key design decisions

| Decision | Choice | Why |
| --- | --- | --- |
| RTOS | Zephyr, pinned to v4.5.1; move to 4.6 LTS (planned for April 2027) once released. The current LTS, 3.7, dates from 2024 | Upstream board support for every target; devicetree lets one app run on all of them; `native_sim` + `ztest` + `twister` for host testing |
| Repo topology | West "T2": this repo is the manifest repo and the application | `west init -m <this repo>` builds a complete workspace with Zephyr and its modules |
| Extensibility | Optional **Zephyr modules** in separate repos, pulled in by a separate manifest repo that imports this one | This repo never references, names or depends on any external module; it builds and flies complete on its own |
| Internal messaging | Zephyr **zbus** channels | Decoupled publish/subscribe between sensors, estimator, state machine, logger and optional modules |
| Logging storage | Raw SPI NOR partition with a custom append-only record format | Predictable timing at 1 kHz; no filesystem overhead or metadata wear during flight |
| Core algorithms | Hardware-free C library with host tests | Estimator, state machine and record format tested with `ztest` on `native_sim` and replayed flights |

## 3. Targets

| Target | Zephyr board | Role |
| --- | --- | --- |
| WeAct Black Pill V2.x (STM32F411CEU6) | `blackpill_f411ce` | **Flight board.** 128 KB RAM, 512 KB flash; W25Q128 SPI flash soldered on the back footprint (SPI1 PA4-PA7 on V2.1+; MISO on PB4 on V2.0, check the revision) |
| NUCLEO-F303K8 | `nucleo_f303k8` | Bench board with built-in debugger; backup flight board (12 KB main RAM plus 4 KB CCM: no shell, reduced pre-launch buffer, see §6) |
| NUCLEO-F411RE | `nucleo_f411re` | Bench board with the same MCU as the flight board |
| NUCLEO-H723ZG | `nucleo_h723zg` | HIL playback host (separate small app in `tools/hil-host/`) |
| Host | `native_sim/native/64` | Unit tests and recorded-flight replay. Linux only; on macOS use `tools/host-tests.sh` (Docker) |

Board differences live in `boards/*.overlay` and `boards/*.conf`, never in application code.

## 4. Hardware

Shopping list, flash soldering, wiring, flight build and test rocket: [hardware.md](hardware.md).

| Item | Purpose | Notes |
| --- | --- | --- |
| WeAct Black Pill (genuine WeAct, F411 not F401) | Flight MCU | |
| W25Q128 (16 MB SPI NOR) | Flight log | Zephyr `jedec,spi-nor` driver |
| Bosch BMP388 | Barometric altitude | Zephyr has an upstream `bosch,bmp388` sensor driver |
| High-g accelerometer, ADXL375 (±200 g) | Boost acceleration | No driver in Zephyr 4.5.1: write one in `drivers/` using the sensor API |
| 6-DoF IMU (LSM6DSOX) | Low-g acceleration, gyro (logged only) | Upstream `st,lsm6dso` driver; verify it accepts the DSOX. ICM-20948 has no driver in Zephyr 4.5.1 |
| 1S LiPo 150-400 mAh, power switch, buzzer | Power and pad status | Buzzer beep codes for state, errors and battery level |

## 5. Architecture

```
  sensor threads (fixed-rate, timer-triggered, ISR timestamps)
        │  zbus: chan_raw_imu, chan_raw_baro, chan_raw_highg
        ▼
  estimator (3-state KF)  ──► zbus: chan_state_estimate
        │
        ▼
  flight-phase state machine ──► zbus: chan_flight_event
        │
        ▼
  logger (ring buffer → SPI NOR, CRC'd records)      status (buzzer, LED)
        │
        └── USB CDC / UART download ──► tools/ (Python decode, plot, OpenRocket compare)

  optional external modules: subscribe to zbus channels, may publish their own
  log records through the logger API (see §8)
```

### Threads (priorities high → low)

1. **Sampling:** timer-triggered reads; timestamps from a free-running hardware timer captured as close to the sample as possible.
2. **Estimator + state machine:** runs on each new sample set.
3. **Logger:** drains the log queue to flash in page-aligned batches.
4. **Status / shell:** buzzer, LED, and a Zephyr shell on USB or UART for pad checks and log download (shell disabled after arming if it affects timing).

Measure and record loop jitter, CPU load and stack high-water marks per thread; keep results in `docs/results.md`.

## 6. Core components

### Estimator (`lib/estimator`)

- States: altitude, vertical velocity, accelerometer bias.
- Prediction from vertical acceleration (low-g accel, switching to high-g when the low-g part saturates; document the blending rule).
- Correction from barometric altitude (pressure → altitude with a documented model; ground reference captured on the pad).
- Barometer gating: reject or down-weight measurements with large innovations, to handle ejection-charge pressure spikes and transonic pressure errors.
- Tunable process and measurement noise in Kconfig or a config struct; document defaults and how they were chosen.

### Flight-phase state machine (`lib/flight_state`)

| Transition | Condition (all need N consecutive samples; values configurable) |
| --- | --- |
| PAD → BOOST | Acceleration above threshold **and** estimated velocity rising |
| BOOST → COAST | Acceleration below threshold (burnout) |
| COAST → APOGEE | Estimated vertical velocity crosses zero **and** barometric altitude trend confirms descent |
| APOGEE → DESCENT | Immediately after the APOGEE event is logged |
| DESCENT → LANDED | Altitude and acceleration stable for several seconds |

- Every transition publishes a `chan_flight_event` message and writes an event record.
- Include lockouts (for example no APOGEE detection within a minimum time after BOOST) so noise cannot skip phases.
- The state machine only **reports** events; nothing in this repo acts on them physically.

### Logger (`lib/log_format` + `app/logger`)

- Fixed-size binary records: type, sequence number, timestamp, payload, CRC-16.
- Record types: raw IMU, raw high-g, raw baro, state estimate, flight event, status/battery, and a reserved range for external modules.
- Pre-launch ring buffer in RAM, flushed when BOOST is detected (target about 2-5 s on the Black Pill). On the F303K8, 1 s at 500 Hz and about 24 bytes per record is already 12 KB, all of its main RAM: use a lower rate, smaller records or a shorter window.
- Rate schedule: full rate through BOOST and COAST, reduced after APOGEE, minimal after LANDED.
- Power-loss tolerance: append-only, page-aligned writes; on boot, scan for the last valid record and resume; never erase a flight log automatically.
- A header record per flight with firmware version, config hash, board and sensor IDs.

### Ground tools (`tools/`)

- `rfc-download`: pull logs over the shell/USB.
- `rfc-decode`: records → CSV/Parquet, with CRC and sequence-gap report.
- `rfc-plot`: altitude (filtered vs raw baro), velocity, acceleration, flight events.
- `rfc-compare`: overlay with an OpenRocket CSV export.
- Single source of truth for the record format shared by firmware and tools (generate the Python decoder from a format definition, or test both against shared fixtures).

## 7. Testing and HIL

- **Host (`native_sim`):** `ztest` suites for the estimator, state machine and log format, run by `twister` in GitHub Actions.
- **Recorded and simulated flights:** `sim/profiles/` holds OpenRocket exports and synthetic profiles, including edge cases: ejection pressure spike, baro dropout, accelerometer saturation, early-apogee noise, pad bumps. Tests assert event times and apogee error bounds.
- **Sensor source swap:** a devicetree-selected "playback" sensor backend replaces real sensors so the same application consumes replayed data on any target.
- **HIL:** `tools/hil-host/` on the NUCLEO-H723ZG streams a profile to a flight or bench board over UART (CAN later), time-stamped; the flight board's logs are compared against the profile's truth.
- **Bench checks before any flight:** stairwell or elevator baro test, vibration test of flash and connectors, full-battery pad-time test, power-cut-during-logging test.

## 8. Extension model (optional external modules)

The framework is complete on its own. External Zephyr modules can add features without changing this repo:

- They are built into a separate workspace whose own manifest imports this repository plus the module repos.
- They may **subscribe** to the public zbus channels (`chan_raw_*`, `chan_state_estimate`, `chan_flight_event`).
- They may **write log records** in the reserved record-type range via the logger API, so their data appears in the same flight log.
- This repository provides **no actuator, servo, pyro, or steering interfaces and no placeholders for them**. An external module that needs outputs brings its own drivers and devicetree entirely in its own repository, subject to `SCOPE.md`.
- This repository must not name, document or reference any specific external module.

## 9. Repository layout

```
rocket-flight-computer/
  west.yml                  pins Zephyr and required modules
  CMakeLists.txt  prj.conf  Kconfig  VERSION  sample.yaml
  zephyr/module.yml         exposes lib/ and include/ to all builds
  include/rfc/              public zbus channels and message types
  SCOPE.md  README.md  LICENSE
  boards/                   *.overlay, *.conf per target
  app/                      main, threads, zbus channel definitions, shell commands
  lib/
    estimator/  flight_state/  log_format/
  drivers/                  out-of-tree sensor drivers if needed (e.g. ADXL375), playback backend
  tests/                    ztest suites (native_sim)
  sim/profiles/             flight profiles for tests and HIL
  tools/                    Python ground tools; hil-host/ (H723 app)
  docs/
    hardware.md  design.md  results.md  safety.md  flights/  images/
  .github/workflows/        build all targets, twister on native_sim, format/lint
```

## 10. Milestones (each ends with a PR, green CI, and `docs/results.md` updated)

1. **Skeleton.** West workspace, app builds for all targets and `native_sim`; CI running; shell and blinky on the Black Pill.
2. **Sensors.** BMP388, IMU and high-g reads at fixed rates with timestamps; jitter measured.
3. **Logging.** Record format, SPI NOR logger, power-cut tolerance, download and decode tools.
4. **Estimator + state machine.** Implemented and passing host tests against simulated and edge-case profiles.
5. **HIL.** H723 playback host; bench board passes every profile.
6. **Ground tests.** Barometer, vibration, battery and power-cut checks pass on the Black Pill.
7. **First flight.** Estes D12-3, or a C11-3 if the weighed rocket is under its limit (see [hardware.md](hardware.md#which-motor)); logger only; flight report in `docs/flights/`.
8. **Later (still within scope):** LoRa telemetry downlink, GPS for recovery location.

**Done for release 1:** logs from at least two flights, plots of filtered vs raw barometric altitude, apogee detected within a fraction of a second of the true peak, and all host and HIL tests green.

## 11. Safety

- Fly under the NAR Model Rocket Safety Code, at a club launch or a large open field, with certified commercial motors only.
- Stay within the kit's rated payload weight for the motor used.
- Secure the battery and board; keep the logger out of the recovery path.
- Check local fire restrictions before any launch.

## 12. License

MIT. See `LICENSE`.

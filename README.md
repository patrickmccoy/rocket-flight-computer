# rocket-flight-computer

Open-source model rocket flight computer framework on [Zephyr RTOS](https://zephyrproject.org/). It fuses barometer and accelerometer data with a Kalman filter, detects flight phases including apogee, and logs high-rate flight data for post-flight analysis.

**This is a passive data logger.** It has no guidance, control, actuator or pyro outputs; recovery is handled by the rocket motor's own ejection charge. See [SCOPE.md](SCOPE.md) for what belongs in this repository and what never does.

> **Status:** skeleton. The firmware builds for every target and boots on the host, with idle threads, a shell and a heartbeat LED. It does not read sensors or log yet, and has not run on real hardware. Plan: [docs/PROJECT.md](docs/PROJECT.md).

## Planned features (release 1)

- Altitude, vertical velocity and accelerometer-bias estimation (3-state Kalman filter with barometer spike rejection)
- Flight-phase detection: pad → boost → coast → apogee → descent → landed
- Pre-launch ring buffer and 500-1000 Hz logging to SPI NOR flash, tolerant of power loss
- Python ground tools to download, decode, plot and compare flights with OpenRocket
- Host tests on `native_sim` and hardware-in-the-loop playback of recorded and simulated flights

## Hardware

| Target | Zephyr board | Role |
| --- | --- | --- |
| WeAct Black Pill V2.x (STM32F411CEU6) + W25Q128 flash | `blackpill_f411ce` | Flight board |
| NUCLEO-F303K8 / NUCLEO-F411RE | `nucleo_f303k8` / `nucleo_f411re` | Bench and debug boards |
| NUCLEO-H723ZG | `nucleo_h723zg` | Hardware-in-the-loop playback host |

Sensors: Bosch BMP388 barometer, ADXL375 high-g accelerometer, LSM6DSOX 6-DoF IMU.

Shopping list, soldering guide, wiring, flight build and test rocket: [docs/hardware.md](docs/hardware.md).

## Getting started

You need Python 3.12+, CMake 3.28+, Ninja, and an Arm compiler: either the [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) or the [Zephyr SDK](https://docs.zephyrproject.org/latest/develop/toolchains/zephyr_sdk.html). Allow about 3 GB of disk space. West puts Zephyr *beside* this repository, so give the workspace its own folder:

```sh
mkdir rfc-workspace && cd rfc-workspace
git clone https://github.com/patrickmccoy/rocket-flight-computer
python3 -m venv .venv && source .venv/bin/activate
pip install west
west init -l rocket-flight-computer
west update --narrow -o=--depth=1
pip install -r zephyr/scripts/requirements-base.txt
```

For the Arm GNU Toolchain, set these in each new shell (the Zephyr SDK is found automatically):

```sh
export ZEPHYR_TOOLCHAIN_VARIANT=gnuarmemb
export GNUARMEMB_TOOLCHAIN_PATH=/path/to/toolchain   # the folder containing bin/
```

Build from the workspace folder:

```sh
west build -p auto -b blackpill_f411ce rocket-flight-computer
```

### Flashing the Black Pill

Install `dfu-util`. Hold **BOOT0**, press and release **NRST**, then release **BOOT0**, and run:

```sh
west flash
```

Press **NRST** if the board does not restart by itself. Open its USB serial port with any terminal program and try `rfc version`, `rfc status` and `rfc flash`.

### Tests

```sh
rocket-flight-computer/tools/host-tests.sh          # firmware tests in Docker, macOS or Linux
cd rocket-flight-computer/tools && uv run pytest    # Python tools
```

## Safety

Fly under the NAR Model Rocket Safety Code, at a club launch or a large open field, with certified commercial motors only. Stay within the kit's rated payload weight, and check local fire restrictions before any launch.

## License

[MIT](LICENSE)

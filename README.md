# rocket-flight-computer

Open-source model rocket flight computer framework on [Zephyr RTOS](https://zephyrproject.org/). It fuses barometer and accelerometer data with a Kalman filter, detects flight phases including apogee, and logs high-rate flight data for post-flight analysis.

**This is a passive data logger.** It has no guidance, control, actuator or pyro outputs; recovery is handled by the rocket motor's own ejection charge. See [SCOPE.md](SCOPE.md) for what belongs in this repository and what never does.

> **Status:** planning. The design and implementation plan are in [docs/PROJECT.md](docs/PROJECT.md). No firmware yet.

## Features (release 1)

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

Sensors: Bosch BMP388 barometer, ADXL375 high-g accelerometer, 6-DoF IMU (LSM6DSOX or ICM-20948).

## Getting started

Build instructions will land with the first firmware milestone. The workspace will be set up with [west](https://docs.zephyrproject.org/latest/develop/west/index.html):

```sh
west init -m https://github.com/patrickmccoy/rocket-flight-computer rfc-workspace
cd rfc-workspace
west update
west build -b blackpill_f411ce rocket-flight-computer
```

## Safety

Fly under the NAR Model Rocket Safety Code, at a club launch or a large open field, with certified commercial motors only. Stay within the kit's rated payload weight, and check local fire restrictions before any launch.

## License

[MIT](LICENSE)

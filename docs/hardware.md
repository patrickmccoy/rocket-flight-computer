# Hardware: shopping list, flash soldering and prototype wiring

Build guide for the prototype logger on a WeAct Black Pill **V2.1 or later**.

> **Status: not yet built.** This comes from schematics, vendor guides and the Zephyr board files, and has not been tested on real hardware. Checks marked ☐ are to be done on the first build. Photos will be added then ([list](#photos-to-add)).

The pin assignments must match [`boards/blackpill_f411ce.overlay`](../boards/blackpill_f411ce.overlay). Change both together.

## 1. Shopping list

### Electronics

| Qty | Part | What to check when buying |
| --- | --- | --- |
| 1 (+1 spare) | **WeAct Studio Black Pill, STM32F411CEU6, V3.1** (V2.1+ works) | Must be **F411**, not F401. Genuine boards carry the WeAct Studio logo *and* a version number; WeAct links its official stores from its [GitHub page](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1). Buy it without flash fitted, or with a **16 MB** W25Q128 already fitted to skip section 2. |
| 1 (+2 spare) | **Winbond W25Q128JVSIQ** SPI NOR flash, 16 MB | Bare chip, not a module. Package must be **SOIC-8, 208 mil (5.3 mm) wide body**. The narrow 150 mil SOIC-8 does not match the pads. |
| 1 | **BMP388 barometer breakout**, [Adafruit 3966](https://www.adafruit.com/product/3966) | BMP390 boards look alike but are untested with our driver choice. |
| 1 | **ADXL375 ±200 g accelerometer breakout**, [Adafruit 5374](https://www.adafruit.com/product/5374) | Not the ADXL345 (±16 g) or ADXL372. |
| 1 | **LSM6DSOX 6-DoF IMU breakout**, [Adafruit 4438](https://www.adafruit.com/product/4438) | Preferred over the ICM-20948, which has no driver in Zephyr 4.5.1. |
| 1 | Passive piezo buzzer, 3 V | *Passive* (externally driven). An active buzzer only makes one tone. |
| 1 | 1S LiPo, 150-400 mAh, with built-in protection circuit | Connector must match the battery socket. **Polarity is not standardized**: check with a meter. |
| 1 | 1S LiPo charger with selectable current | Charge at 1C or less: 150 mA for a 150 mAh cell. |
| 1 | Battery socket (usually JST-PH 2.0) and slide switch rated ≥ 500 mA | |
| 1 | Schottky diode, 1N5817 or similar | Battery isolation, see section 3. |
| 2 | 100 kΩ resistor | Battery voltage divider |
| 1 | 100 nF ceramic capacitor | Divider filter |
| 1 | 100 Ω resistor | In series with the buzzer |

### Prototyping

| Qty | Part | Notes |
| --- | --- | --- |
| 1 | Solderless breadboard, 830 points | Bench only. **Never fly a breadboard**; the flight build is soldered to perfboard. |
| 1 set | Jumper wires and 2.54 mm pin headers | Keep SPI wires under about 10 cm. |
| 1 | USB-C **data** cable | Charge-only cables do not enumerate. |
| 1 | ST-Link V2 or V3 (optional) | Debugging over SWD. Flashing works over USB without it. |

### Soldering

Temperature-controlled iron with a small chisel or bevel tip, 0.5-0.7 mm solder, flux (gel or pen), desoldering braid, fine tweezers, Kapton tape, isopropyl alcohol with a brush, a magnifier, and a multimeter with continuity mode.

Prices and stock change, so they are not listed here.

## 2. Soldering the flash to the back of the Black Pill

The unpopulated 8-pad footprint on the back is for the flash chip. Solder it **before** the pin headers, while the board still lies flat.

WeAct's [V3.1 schematic](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1/blob/master/Hardware/MiniF4x1Cx_V31%20SchDoc.pdf) (chip U3) wires it as follows. WP and HOLD are tied high and the 100 nF bypass capacitor (C17) is shown in the schematic, so no other parts are needed.

| Chip pin | Signal | Goes to |
| --- | --- | --- |
| 1 | /CS | PA4 |
| 2 | DO (MISO) | PA6 |
| 3 | /WP | 3V3 |
| 4 | GND | GND |
| 5 | DI (MOSI) | PA7 |
| 6 | CLK | PA5 |
| 7 | /HOLD | 3V3 |
| 8 | VCC | 3V3 |

```
            chip, top view
             ┌────────┐
    /CS  1 ──┤●       ├── 8  VCC
     DO  2 ──┤        ├── 7  /HOLD
    /WP  3 ──┤        ├── 6  CLK
    GND  4 ──┤        ├── 5  DI
             └────────┘
```

### Before soldering

1. ☐ Board unplugged, no battery. Check the version printed on the board. **On V2.0, DO goes to PB4 and this firmware will not work.**
2. ☐ Place the chip on the pads without solder. All eight legs must land on pads.
3. ☐ **Find pad 1 with the meter; do not trust the silkscreen alone.** It is the corner pad with continuity to header pin **A4**. Then confirm the corner diagonally opposite (pad 5) has continuity to **A7**, and the other pad at the pad-1 end of the chip (pad 8) has continuity to **3V3**.
4. Find pin 1 on the chip: the dot moulded in the corner.

### Soldering

1. Set the iron to about 320-350 °C for leaded solder, 350-370 °C for lead-free.
2. Flux all eight pads. Put a small amount of solder on **one corner pad only**.
3. Hold the chip with tweezers, pin 1 on pad 1. Reheat that pad and slide the chip in flat.
4. Check alignment on both sides. Reheat the single joint to adjust it now, before soldering anything else.
5. Solder the diagonally opposite corner, then the other six legs. Touch pad and leg together for 1-2 s and feed a little solder.
6. Clear bridges with fresh flux and braid. Avoid long heating: let the board cool between attempts.
7. Clean off the flux and inspect every leg under magnification.

### Checks before applying power

- ☐ **No continuity between 3V3 and GND.** A brief beep as capacitors charge is normal; a steady one is a short.
- ☐ Each chip leg has continuity to the point in the table above. Probe the leg, not the pad.
- ☐ No continuity between neighbouring legs (1-2, 2-3, 3-4, 5-6, 6-7). **7-8 will beep**, as both are 3V3.

### First power-up

1. Power from USB only. Unplug at once if anything gets hot.
2. Flash the firmware (see the [README](../README.md#flashing-the-black-pill)) and open the USB serial port.
3. ☐ Run `rfc flash`. Expect `flash OK, JEDEC ID ef 40 18`.

| Result | Likely cause |
| --- | --- |
| `flash not detected` | Open joint on CS, CLK, DI, DO or VCC; chip rotated; V2.0 board; or a different chip ID. The boot log gives more detail. |
| ID `ef 70 18` in the boot log | W25Q128JV-**IM** variant. Usable, but change `jedec-id` in the overlay. |
| ID `00 00 00` in the boot log | DO not connected, no chip fitted, or the chip has no power |
| LED dark and no USB serial port | DO may be shorted to 3V3: the flash driver then waits forever at boot. Check pins 1-2 and 2-3 for bridges. |

## 3. Prototype wiring

Assemble on a breadboard, one section at a time, with power disconnected. Labels are those printed on the Black Pill (`B13` = PB13).

### Sensors (SPI2, shared bus)

The flash has SPI1 to itself so that log writes never delay sensor reads.

| Black Pill | Signal | LSM6DSOX | ADXL375 | BMP388 |
| --- | --- | --- | --- | --- |
| 3V3 | Power | VIN | VIN | VIN |
| G | Ground | GND | GND | GND |
| B13 | SCK | SCL | SCL | SCK |
| B14 | MISO | DO | SDO | SDO |
| B15 | MOSI | SDA | SDA | SDI / SDA |
| **B12** | IMU chip select | CS | | |
| **A8** | High-g chip select | | CS | |
| **A15** | Baro chip select | | | CS |
| B1 | IMU data ready | INT1 | | |
| B10 | High-g data ready | | INT1 | |
| B5 | Baro data ready (optional) | | | INT |

- On the LSM6DSOX board use the **bottom-row** DO and CS pins; similarly named pins on the other edge serve an auxiliary sensor.
- Power all breakouts from **3V3, not 5V**, so their logic levels match the microcontroller. Leave their `3Vo` outputs unconnected.
- B5 is **not** 5 V tolerant.
- **Possible issue:** sensors of the ADXL345/375 family can mistake traffic for other chips on a shared bus for I²C. If the ADXL375 misbehaves only when the others are connected, move it to its own bus.

### Buzzer and battery sense

| Black Pill | Connects to |
| --- | --- |
| B6 (timer 4 PWM) | 100 Ω → buzzer → GND |
| A1 (ADC) | Midpoint of the divider: switched battery + → 100 kΩ → **A1** → 100 kΩ → GND, with 100 nF from A1 to GND |

A full 4.2 V cell reads 2.1 V at A1.

### Power

```
 LiPo + ──► switch ──┬──► Schottky (stripe toward 5V) ──► 5V pin ──► on-board 3.3 V regulator
                     └──► battery-sense divider
 LiPo − ─────────────────────────────────────────────────► G
```

**The diode is a safety part, not optional.** With USB plugged in, the 5V pin sits near 5 V. Without the diode that would charge the LiPo directly with no charge control, which is a fire risk.

- Never connect the LiPo to **3V3**: a full cell is 4.2 V.
- Charge the battery only on its own charger, disconnected from the board.
- ☐ The diode and regulator both drop voltage, so 3V3 sags as the cell empties. Measure 3V3 against battery voltage and use the result to set the low-battery warning.

### Pins already in use

| Pins | Use |
| --- | --- |
| A4-A7 | Flash on the back. Connect nothing else, even though they are on the header. |
| A11, A12 | USB |
| A13, A14 | SWD debug header |
| A0 | KEY button |
| C13 | On-board blue LED |
| C14, C15 | 32 kHz crystal |
| B2 | BOOT1, pulled down on the board |
| B4 | Leave free; users [report](https://www.micropython.org/download/WEACT_F411_BLACKPILL) unreliable input behaviour with flash fitted |
| A9, A10 | Reserved for the UART link to the hardware-in-the-loop host |

Free for later: A2, A3, B0, B3, B7, B8, B9.

## 4. Bring-up order

1. ☐ Bare board over USB: LED flashes once a second, `rfc version` responds.
2. ☐ Flash soldered: `rfc flash` reports the ID.
3. ☐ 3V3 and GND to the breakouts only. Check 3V3 is 3.2-3.4 V and nothing is warm.
4. ☐ One sensor at a time. Sensor firmware arrives in milestone 2.
5. ☐ Buzzer and divider. Compare A1 with half the battery voltage.
6. ☐ Battery power last, with polarity measured first.

For flight, rebuild on perfboard with soldered joints. Mount the ADXL375 and IMU rigidly, with one axis along the rocket, and record the orientation. The barometer needs a vented bay and shielding from light and direct airflow.

## Photos to add

Put photos in `docs/images/` and link them from the matching section.

- [ ] `blackpill-front.jpg`, `blackpill-back.jpg`: version marking and empty flash pads
- [ ] `flash-alignment.jpg`: chip placed, pin 1 visible
- [ ] `flash-soldered.jpg`: finished joints
- [ ] `breadboard-overview.jpg`, `breadboard-sensors.jpg`
- [ ] `power-wiring.jpg`: switch, diode and divider
- [ ] `flight-build.jpg`: perfboard version

## Sources

- [WeAct Black Pill repository](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1): schematics and pinout
- [Zephyr board page](https://docs.zephyrproject.org/latest/boards/weact/blackpill_f411ce/doc/index.html): V2.0 versus V2.1+ flash routing
- Adafruit guides: [BMP388](https://learn.adafruit.com/adafruit-bmp388-bmp390-bmp3xx), [ADXL375](https://learn.adafruit.com/adafruit-adxl375), [LSM6DSOX](https://learn.adafruit.com/lsm6dsox-and-ism330dhc-6-dof-imu)

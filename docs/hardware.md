# Hardware: electronics, flight build and test rocket

Build guide for the logger on a WeAct Black Pill **V2.1 or later**, from shopping list to a C/D motor test rocket.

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
| 1 | Solderless breadboard, 830 points | Bench only. **Never fly a breadboard**; the flight build is soldered to perfboard ([section 5](#5-flight-build-perfboard-and-sled)). |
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

## 5. Flight build: perfboard and sled

### Which body tube

**Use BT-60 or larger. BT-50 is too small for these parts.**

| Tube | Inside diameter | Room around a 20.8 mm wide Black Pill | Verdict |
| --- | --- | --- | --- |
| BT-50 | 24.1 mm | 12 mm in total, above and below | No: the board stack fills it, leaving no space for a battery. The 25.4 mm breakouts do not fit crosswise. Would need a custom PCB. |
| BT-55 | about 32.6 mm | 25 mm | Possible but cramped; not covered here |
| **BT-60** | about 40.5 mm | 35 mm | **Recommended** |

Inside diameters for BT-55 and BT-60 are nominal. Measure your tube before cutting.

### Perfboard size

Use **two 30 × 70 mm double-sided perfboards** (2.54 mm pitch, plated holes), a common stock size that needs no cutting. Mount them back to back on a central sled.

| Board | Carries | Space used along the 70 mm |
| --- | --- | --- |
| A, controller | Black Pill (52.8 × 20.8 mm), Schottky diode, battery and switch connections | 53 mm |
| B, sensors | LSM6DSOX, ADXL375 and BMP388, each 25.4 × 17.8 mm, mounted crosswise; buzzer and divider | 54 mm |

```
   Cross-section in BT-60 (40.5 mm inside)      Side view, about 110 mm long

            .-----------.                        nose ▲
          /   Black Pill  \                           ┌────────┐
         |  ═══ board A ═══ |   30 mm wide            │ battery│  strapped and padded
         | ─────  sled ──── |   about 39 mm wide      ├───┬────┤
         |  ═══ board B ═══ |   30 mm wide            │ A │ B  │  70 mm boards,
          \    sensors    /                           │   │    │  one per face
            '-----------'                             └───┴────┘
                                                 tail ▼
```

With 3 mm spacers and a 3 mm sled, each side reaches about 13.5 mm from the centre line. The limit there is 17 mm for the Black Pill and 15.5 mm for the breakouts.

### Extra parts

| Qty | Part |
| --- | --- |
| 2 (+1 spare) | 30 × 70 mm double-sided perfboard |
| 1 | Sled: 3 mm light plywood or a 3D print, 39 × 110 mm; sand to a sliding fit |
| 8 | M2 nylon screws, nuts and 3 mm spacers |
| 1 | Small hook-and-loop strap and thin foam for the battery |
| | 26-28 AWG stranded silicone wire, heat-shrink |

### Assembly

1. Get everything working on the breadboard first (section 4).
2. Solder the flash to the Black Pill before its headers. Check that the header spacers keep the flash clear of board A.
3. Solder the Black Pill straight to board A. Sockets add height and can shake loose.
4. Solder the breakouts to board B **flat and rigid**. Line up one axis of the IMU and the ADXL375 with the long edge of the board, and write down which axis points to the nose and its sign.
5. Wire as in section 3. Keep the SPI wires between boards short, and anchor every wire near its joint with a dab of hot glue.
6. Strap the battery at the nose end with foam around it. Use a strap *and* tape: it is the heaviest part and boost pushes it toward the tail. Keep screw tips away from the cell.
7. Place the switch where a small hole in the tube lets you reach it on the pad.
8. Repeat the section 4 checks, then shake the sled hard with power on. `rfc status` uptime must not reset.
9. ☐ Weigh the finished sled with its battery. **Target: 60 g or less**, about the weight of an egg.

## 6. Rocket for C and D motor test flights

> **Do not fly this for data yet.** The firmware does not read sensors or log until later milestones, and the ground tests in milestone 6 come first. You can build the rocket and fly it with a dummy weight now.

### Which kit

| | **Estes Green Eggs (7301): start here** | Apogee Kestrel (05063): step up |
| --- | --- | --- |
| Why | Designed to lift an egg, which is about our payload | Long BT-60 bay and a 29 mm mount, for larger motors later |
| Payload bay | Clear, sized for one or two eggs. Diameter not published: **measure it before cutting the sled** | 9 in (230 mm) BT-60 tube, less the coupler and nose cone shoulder |
| Size | 23.6 in long, 1.8 in maximum diameter | 33.9 in long, BT-60 |
| Kit weight | 3.5 oz (99 g) | Not published: weigh it |
| 24 mm motors | C11-3 or D12-3 with a payload | D12-5 listed (about 825 ft empty), using the included 24 mm adapter |
| Level | Intermediate | Skill level 3: build one or two simpler rockets first |

Kit links: [Green Eggs](https://estesrockets.com/products/green-eggs), [Kestrel](https://www.apogeerockets.com/Model-Rocket-Kits/Skill-Level-3-Model-Rocket-Kits/Kestrel) ([instructions, PDF](https://www.apogeerockets.com/downloads/PDFs/05063-Kestrel-instructions.pdf)). Check stock before planning around either one.

### Which motor

Estes publishes a maximum liftoff weight for each motor. Liftoff weight includes the rocket, motor, payload, wadding, glue and paint.

| Motor | Maximum liftoff weight | Left for payload in a Green Eggs |
| --- | --- | --- |
| C11-3 | 170 g | **About 39 g** (170 − 99 kit − 32 motor), before glue and paint |
| D12-3 | 396 g | Ample: about 200 g at liftoff with a 60 g payload |
| D12-5 | 283 g | The 5 s delay suits lighter, faster rockets |

**Plan on the D12-3.** A 60 g sled puts the C11-3 over its limit, even though Estes lists that motor for flying an egg. Use the C11-3 only if your *weighed* total is under 170 g. Use the 24 mm C11, not the smaller 18 mm C6.

### Fitting the flight computer

1. **Build the kit by its own instructions.** Do not change the fins, motor mount or recovery system.
2. **Keep ejection gas out of the payload bay.** It must be closed at the bottom by a bulkhead with no gaps. Hot gas would damage the electronics and corrupt the pressure reading.
3. **Drill three vent holes, about 1.6 mm (1/16 in)**, evenly spaced around the bay at the same height. Keep them away from the nose cone joint and anything that sticks out, and deburr them. This follows the common rule of one 1/4 in hole per 100 in³ of bay, split three ways.
4. **Shade the barometer.** Light can disturb it, and the Green Eggs bay is clear. Use opaque tape or open-cell foam, and do not seal the sensor or cover the vents.
5. **Pack the sled** with foam at both ends so it cannot slide or rotate. In a bay wider than BT-60, add foam rails at the sides.
6. **Secure the nose cone to the payload bay** with tape or removable rivets. The rocket must separate *below* the bay, where the parachute is.
7. **Check the balance** with motor, parachute and payload fitted. A payload near the nose moves the balance point forward, which helps stability. Confirm it is at least one body diameter ahead of the center of pressure, using an [OpenRocket](https://openrocket.info/) model of your rocket.

### Test sequence

1. ☐ **Dummy flight:** same motor, with a weight matching the sled. Confirms stability, delay and a gentle landing.
2. ☐ **Logger flight:** same rocket, motor and weight, after milestone 6 passes.
3. ☐ Repeat for the second flight that release 1 requires.

### Launch day

- ☐ Battery charged, and its voltage checked under load
- ☐ Total liftoff weight measured and under the motor's limit
- ☐ Vents clear, sled tight, nose cone secured
- ☐ Fresh recovery wadding; parachute slides out freely
- ☐ Logger switched on and confirmed running **before** the igniter is connected
- ☐ Launch rod size matches the kit, in calm wind
- ☐ After landing: remove the launch key, recover the rocket, download the log, then switch off

Follow the current [NAR Model Rocket Safety Code](https://www.nar.org/safety-information/model-rocket-safety-code/) for site size, distance and wind limits, and see [safety.md](safety.md). Older editions list a minimum site dimension of 400 ft for C and 500 ft for D motors; check the current table.

### Later: larger AeroTech motors

Not covered yet. The BT-60 sled is meant to carry over to the Kestrel, which takes 29 mm motors up to G. That section will need a stronger build, a recheck of mass and stability, and a larger field. High-power rocketry stays outside this project ([SCOPE.md](../SCOPE.md)).

## Photos to add

Put photos in `docs/images/` and link them from the matching section.

- [ ] `blackpill-front.jpg`, `blackpill-back.jpg`: version marking and empty flash pads
- [ ] `flash-alignment.jpg`: chip placed, pin 1 visible
- [ ] `flash-soldered.jpg`: finished joints
- [ ] `breadboard-overview.jpg`, `breadboard-sensors.jpg`
- [ ] `power-wiring.jpg`: switch, diode and divider
- [ ] `flight-board-a.jpg`, `flight-board-b.jpg`: both perfboards
- [ ] `sled.jpg`, `sled-in-bay.jpg`
- [ ] `rocket.jpg`: finished rocket, with vent holes visible

## Sources

- [WeAct Black Pill repository](https://github.com/WeActStudio/WeActStudio.MiniSTM32F4x1): schematics and pinout
- [Zephyr board page](https://docs.zephyrproject.org/latest/boards/weact/blackpill_f411ce/doc/index.html): V2.0 versus V2.1+ flash routing
- Motor limits: [C11-3](https://estesrockets.com/products/c11-3-engines), [D12-3](https://estesrockets.com/products/d12-3-engines), [D12-5](https://estesrockets.com/products/d12-5-engines)
- Vent sizing: [FreeCAD Rocket vent hole calculator](https://reqrefusion.github.io/FreeCAD-Documentation-html/wiki/Rocket_Vent_Hole_Size_Calculator.html)
- Breakout sizes: Adafruit's published PCB files. The older BMP388 board without STEMMA QT connectors is 21.6 × 16.5 mm
- Adafruit guides: [BMP388](https://learn.adafruit.com/adafruit-bmp388-bmp390-bmp3xx), [ADXL375](https://learn.adafruit.com/adafruit-adxl375), [LSM6DSOX](https://learn.adafruit.com/lsm6dsox-and-ism330dhc-6-dof-imu)

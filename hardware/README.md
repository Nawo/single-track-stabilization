# Hardware

Wiring diagrams (KiCad 9) of both models – there is no custom PCB, the electronics are modules wired by hand
inside the 3D-printed frame.

| File | Model |
|---|---|
| [`kicad/gyroscope.kicad_sch`](kicad/gyroscope.kicad_sch) · [PDF](pdf/gyroscope.pdf) | gyroscope (2 × A2212 + ESC, MG995 gimbal servo) |
| [`kicad/reaction_wheel.kicad_sch`](kicad/reaction_wheel.kicad_sch) · [PDF](pdf/reaction_wheel.pdf) | reaction wheel (Nidec 24H) |

Custom symbols/footprints (ESP32-DevKitC, L6362A) are in `kicad/footprints/Custom library.pretty`.

## Bill of materials (per model)

| Part | Role | Notes |
|---|---|---|
| ESP32 DevKit (NodeMCU-32S) | controller | FreeRTOS, Wi-Fi/MQTT |
| MPU6050 | IMU – roll angle | I²C; very sensitive to flywheel vibration (see lessons learned) |
| INA226 | voltage / current / power | used for the energy comparison |
| MP1584 | buck 7.4 V → 5 V | non-isolated |
| MG995 servo | steering (+ gimbal tilt in the gyro model) | rated 4.8–7.2 V but wired to the battery rail (see below); too slow/weak for self-righting |
| Nidec 24H BLDC (built-in driver + encoder) | reaction wheel | **rated 12 V – was run from 2S 7.4 V** |
| 2 × XXD A2212 + 2 × HW30A ESC | flywheels (gyro model) | 2–3S |
| LiPo 2S 7.4 V 2200 mAh | battery | moving to 3S needs a separate servo BEC – see *Power* below |
| FlySky i-BUS receiver | RC control | optional |
| 608ZZ bearings, steel flywheels Ø50 × 8 mm (120 g) | mechanics | |

## Power (from the schematic netlist)

```
LiPo 2S ──INA226 shunt──┬── Nidec 24H (VDD)            rated 12 V  → under-volted at 7.4 V
                        ├── MG995 servo(s) (+)         rated 4.8–7.2 V → over-volted at 8.4 V (full 2S)
                        ├── HW30A ESCs (gyro model)    2–3S
                        └── MP1584 ──5 V──┬── ESP32 (EXT_5V)
                                          ├── MPU6050
                                          └── Nidec encoder VCC
```

Upgrading to **3S** (11.1 V nominal, 12.6 V full) suits the Nidec, ESCs, A2212 and MP1584, but the
servos must then get their own 5–6 V BEC – on the battery rail 12.6 V would destroy them. Also check the
maximum supply voltage of your exact Nidec 24H variant (12.6 V is slightly above the 12 V nominal).
The schematic is a wiring diagram drawn after the build – verify on the real model before changing the battery.

## Pin mapping (from `firmware/src/Settings/utils.h`)

| Signal | GPIO |
|---|---|
| I²C SDA / SCL (MPU6050, INA226, OLED) | 21 / 22 |
| MPU6050 INT | 19 |
| Steering servo | 2 |
| Gyro: gimbal servo | 15 |
| Gyro: ESC 1 / ESC 2 | 5 / 17 |
| Reaction wheel: Nidec PWM / DIR / BRAKE | 5 / 17 / 18 |
| Reaction wheel: Nidec encoder A / B | 23 / 15 |
| Drive motor (Nidec): PWM / DIR / BRAKE | 4 / 0 / 16 |

## Known issues

- KiCad ERC reports 5 errors (gyroscope) and 8 (reaction wheel): mostly custom symbols with unnumbered pins
  (`duplicate_pins`, `pin_to_pin` on GND) and unused ESP32 pins without no-connect flags. They come from the
  drawing, not from verified faults in the built models – cleaning them up is on the [roadmap](../docs/roadmap.md).
- The thesis (section 3.8) says power and logic circuits are galvanically isolated – they are not;
  the MP1584 is a non-isolated buck converter with a common ground.

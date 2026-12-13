# Single-track vehicle stabilization: reaction wheel vs. gyroscope

🇵🇱 [Wersja polska](README.pl.md)

Two small, remote-controlled, 3D-printed "motorbikes" that keep themselves upright: one with a
**reaction wheel**, one with a **control moment gyroscope** (two counter-rotating flywheels on a servo gimbal).
Both share the same platform, electronics and firmware, so the two methods can be compared directly.

This was my engineering (BSc) thesis at Poznan University of Technology (2025). It is published here
**with everything that went wrong**, so the project can be continued, not just admired.

![Both models](docs/media/both-models.jpg)

| Reaction-wheel model | Gyroscope model |
|---|---|
| ![Reaction wheel model](docs/media/reaction-wheel-model-side.jpg) | ![Gyroscope model](docs/media/gyro-model-side.jpg) |

## Results in one table

| | Reaction wheel | Gyroscope* |
|---|---|---|
| Max. static tilt recovered | 6° | 13° |
| Average tilt while driving | 1.2° | – |
| Time back to neutral | 300 ms | 450 ms |
| Average power | 0.9 W | 5 W |
| Self-righting from lying position | ❌ (~6°) | ❌ (~13°) |
| Mass | 845 g | 1290 g |

\*approximate: vibration of the flywheels prevented dynamic tests.

**The biggest mistake:** the 12 V Nidec motor of the reaction wheel ran from a 2S (7.4 V) battery, i.e. at
roughly 38 % of its power. The full list, with fixes, is in **[Lessons learned](docs/lessons-learned.md)**.

## Repository layout

| Folder | Content |
|---|---|
| [`firmware/`](firmware) | ESP32 + FreeRTOS firmware (PlatformIO), PID, MQTT, telemetry plotter |
| [`hardware/`](hardware) | KiCad wiring diagrams (+ PDF), BOM, pin mapping, power distribution |
| [`mechanical/`](mechanical) | Fusion 360 originals, STEP/STL exports, export script |
| [`server/`](server) | Docker Compose: Mosquitto + Node-RED (+ optional InfluxDB/Grafana) |
| [`thesis/`](thesis) | LaTeX sources and **[the thesis PDF](thesis/metody-stabilizacji-pojazdow-jednosladowych.pdf)** (Polish) |
| [`docs/`](docs) | [lessons learned](docs/lessons-learned.md), [roadmap](docs/roadmap.md), photos |

## Quick start

```bash
# 1. ground station (MQTT broker + Node-RED)
cd server && docker compose up -d

# 2. firmware
cd ../firmware
cp src/Settings/secrets.example.h src/Settings/secrets.h    # Wi-Fi + IP of the MQTT broker
pio run -e reaction_wheel -t upload                          # or -e gyro
```

Print the parts from `mechanical/stl` (PLA, 0.2 mm, 15–30 % infill), wire the modules according to
`hardware/pdf`, then tune the PID live over MQTT (see [firmware/README](firmware/README.md)).

## How it works

- **Sensing:** MPU6050 (DMP) gives the roll angle; INA226 measures the power for the energy comparison.
- **Reaction wheel:** PID on the roll angle → torque from accelerating/braking the Nidec 24H wheel.
- **Gyroscope:** two flywheels spin at ~15 000 rpm in opposite directions; PID tilts the gimbal with a
  servo, and the gyroscopic precession produces the stabilizing torque. Counter-rotation cancels the yaw
  side effect when steering.
- **Control:** FreeRTOS tasks + queues on both ESP32 cores; telemetry and commands over MQTT, Node-RED
  dashboard, optional FlySky i-BUS RC receiver.

## Contributing

Issues and pull requests are welcome, especially anything from the [roadmap](docs/roadmap.md): re-testing on
3S, a parametric reaction wheel in FreeCAD/build123d, balanced flywheels, better filtering.
If you build one, please share photos and numbers in an issue.

## License

| Part | License |
|---|---|
| Firmware, scripts, configuration | [MIT](LICENSE) |
| Hardware & mechanical design (KiCad, Fusion, STEP, STL) | [CERN-OHL-P-2.0](LICENSES/CERN-OHL-P-2.0.txt) |
| Thesis text, own photos and figures, documentation | [CC BY 4.0](LICENSES/CC-BY-4.0.txt) |

Third-party material keeps its own terms; see [thesis/README](thesis/README.md#third-party-material).

Author: Roman Nawrot · supervisor: dr hab. inż. Konrad Urbański · Poznan University of Technology, 2025

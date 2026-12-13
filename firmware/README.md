# Firmware

ESP32 (Arduino core 2.0.x on FreeRTOS), built with [PlatformIO](https://platformio.org/).
One code base, two vehicles – selected by the build environment.

```bash
cd firmware
cp src/Settings/secrets.example.h src/Settings/secrets.h   # Wi-Fi + MQTT credentials (git-ignored)
pio run -e reaction_wheel -t upload                          # or: -e gyro
pio device monitor
```

## Architecture

FreeRTOS tasks on both cores, communicating through queues (`sensorsDataQueue`, `pidConfigQueue`,
`steeringMotorQueue`):

| Task | Core | Job |
|---|---|---|
| Sensors | 1 | MPU6050 roll angle (DMP), INA226 power |
| Compute PID | 1 | PID on roll angle → Nidec PWM (reaction wheel) or gimbal servo angle (gyro) |
| Motor | 0 | steering servo, drive motor, flywheel ESCs |
| WiFi / MQTT | 0 | connection handling, telemetry publishing |
| Loop (receive) | – | MQTT commands (JSON) |

Controller details (from the thesis):

- **Reaction wheel:** output −255…255 PWM, `Kp = 60, Ki = 0.01, Kd = 4.5`, plus a slow set-point
  correction `accum -= u/500` (clamped ±1), `Setpoint = −accum`.
- **Gyroscope:** output −90…90° servo, `Kp = 2, Ki = 5, Kd = 6` (not fully tuned), set-point drift towards
  neutral `accum = clamp(accum + u/15, ±0.5)`, `Setpoint = accum + 0.6`.

## MQTT command (JSON on `vehicle/<gyro|reaction>/command`)

```json
{ "autoMode": true, "selfGetUp": false, "speed": 0, "steering": 0,
  "gyroMotorSpeed": 0, "gyroSteering": 0, "reactionMotorSpeed": 0,
  "PID_kp": 60, "PID_ki": 0.01, "PID_kd": 4.5 }
```

PID gains can be changed live, which is how the controllers were tuned.

## Tools

- [`tools/serial_plotter.py`](tools/serial_plotter.py) – live plot of serial telemetry (roll, wheel RPM,
  power, PID output) with CSV export. `pip install pyserial matplotlib`, set `SERIAL_PORT` at the top.

## Notes

- `test/` contains JSON (de)serialization tests inherited from an earlier project; they are not wired to a
  `native` environment yet (roadmap).

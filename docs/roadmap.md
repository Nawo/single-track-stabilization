# Roadmap

The state at the thesis defence is frozen under the git tag `thesis-2025`; development continues on `main`.
Each item below is meant to become a GitHub issue. The *why* behind most of them is in
[lessons learned](lessons-learned.md).

## Power & electronics
- [ ] **Separate 5–6 V BEC for the servos** – they are on the battery rail today (prerequisite for 3S).
- [ ] **Re-test the reaction wheel on 3S** – repeat the push test and the self-righting test from the thesis
      with the same procedure and compare against the 2S results (6° self-righting, 300 ms recovery).
- [ ] Clean up the KiCad schematics (ERC: custom symbols with unnumbered pins, missing no-connect flags).

## Mechanics
- [ ] **Export STEP + STL** from the Fusion files (`mechanical/tools/export_to_open_formats`).
- [ ] Parametric reaction wheel in an open tool (FreeCAD or build123d/CadQuery): diameter, rim mass, bolt count.
- [ ] Heavier reaction-wheel rim at a larger radius.
- [ ] Balanced flywheels with a rigid, concentric mount (gyroscope model).
- [ ] Faster gimbal actuator than the MG995 (gyroscope model).

## Firmware
- [ ] Hook the tests to a `native` PlatformIO environment and replace the legacy tests with tests of the
      controller logic (PID set-point correction, command parsing).
- [ ] Log raw MPU6050 data and compute a vibration spectrum (FFT) to choose the filter settings.
- [ ] Self-righting sequence as a state machine (spin-up → brake / gimbal flip → catch with PID).

## Ground station
- [ ] Export the original Node-RED flows to `server/node-red/flows.json`.
- [ ] Grafana dashboard for the InfluxDB telemetry profile.

## Analysis
- [ ] Energy balance for self-righting: the wheel speed and inertia needed to lift the centre of mass
      (70 mm above ground, 845 g / 1290 g models), compared with what 2S and 3S can deliver.

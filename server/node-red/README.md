# Node-RED flows

This folder is mounted as `/data` of the Node-RED container, so `flows.json` saved here is versioned in git.

**Status:** the original flows used in the thesis (control panel + telemetry for both models, see
screenshots in `thesis/figures/node_red_*.jpeg`) were stored in a Docker volume on the original machine
and are not included yet. To add them: open Node-RED → menu → *Export* → *All flows* → save as
`server/node-red/flows.json` (do **not** commit `flows_cred.json`).

## MQTT topics used by the firmware

| Topic | Direction | Model |
|---|---|---|
| `vehicle/reaction/telemetry` | vehicle → server | reaction wheel |
| `vehicle/reaction/command`   | server → vehicle | reaction wheel |
| `vehicle/gyro/telemetry`     | vehicle → server | gyroscope |
| `vehicle/gyro/command`       | server → vehicle | gyroscope |

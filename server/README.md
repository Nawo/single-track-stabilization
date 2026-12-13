# Server (ground station)

Docker Compose stack for remote control and telemetry of the models:

- **Mosquitto** (MQTT broker) – the vehicles publish telemetry and receive commands (incl. live PID tuning),
- **Node-RED** – dashboard / control panel ([flows](node-red/README.md)),
- **InfluxDB + Grafana** – optional long-term logging (`--profile telemetry`).

```bash
cd server
cp .env.example .env          # only needed for the telemetry profile
docker compose up -d          # broker + Node-RED -> http://localhost:1880
docker compose --profile telemetry up -d
```

Then put the IP of this machine into `firmware/src/Settings/secrets.h` (`MQTT_SERVER_IP`).

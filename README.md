# Pepper Farm IoT – ESP32 + Node-RED + InfluxDB + Grafana

This bundle gives you:
- ESP32 DevKit firmware (Wi‑Fi + MQTT, with optional relay control)
- Node-RED flow (parsing, alerts, Influx write, mini dashboard)
- Grafana dashboard (InfluxDB v2)
- Docker Compose for Mosquitto, InfluxDB, Node-RED, Grafana

## Quickstart
1. **Stack**: `cd docker && cp ../.env.example .env && docker compose up -d`
2. **Node-RED**: http://localhost:1880 → Import `../nodered/pepper-flow.json` → set Influx token.
3. **Grafana**: http://localhost:3000 → add Influx datasource (Org `local`, Bucket `farm`, Token from `.env`) → import `../grafana/pepper-dashboard.json`.
4. **Firmware**: open `firmware/pepper-esp32` in PlatformIO → set WiFi & `MQTT_HOST` (your computer LAN IP) → upload.

## Topics
- Telemetry pub: `farm/pepper/telemetry` (JSON `{node,t,rh,soil,leaf}`)
- Command sub: `farm/pepper/pepper-1/cmd/relay` (`ON`/`OFF`)

## Notes
- Calibrate soil sensor in `src/main.cpp` (`SOIL_DRY_RAW`/`SOIL_WET_RAW`).
- For production, secure Mosquitto and Grafana credentials.

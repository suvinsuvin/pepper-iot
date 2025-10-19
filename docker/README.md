# Local IoT Stack (Docker Compose)

Services:
- **Mosquitto** (MQTT) → `tcp://<your-computer-LAN-IP>:1883`
- **InfluxDB v2** → http://localhost:8086 (Org `local`, Bucket `farm`, Token `${INFLUX_TOKEN}`)
- **Node-RED** → http://localhost:1880 (import `../nodered/pepper-flow.json`)
- **Grafana** → http://localhost:3000 (admin/admin12345)

## First run
1. Copy `.env.example` to `.env` and set `INFLUX_TOKEN` (any random string is fine for first boot).
2. `docker compose up -d`
3. In Node-RED, open the Influx node config and paste the same token.
4. Import the flow JSON; deploy.
5. In Grafana, add InfluxDB v2 datasource named **InfluxDB** (URL `http://localhost:8086`, Org `local`, Token `${INFLUX_TOKEN}`, Default bucket `farm`), then import the dashboard JSON.

**ESP32 note:** set `MQTT_HOST` in the firmware to your **computer's LAN IP** so the board can reach Mosquitto.

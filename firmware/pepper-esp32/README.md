# Pepper ESP32 Firmware (PlatformIO)

**Board:** ESP32 DevKit (ESP32-WROOM)
**Sensors:** DHT22 on GPIO4, Soil moisture (analog) on GPIO34, Leaf wetness (analog) on GPIO35
**Optional:** Relay on GPIO27 (ON/OFF via MQTT)

## Build
1. Install PlatformIO (VS Code extension).
2. Open this folder (`firmware/pepper-esp32`).
3. Edit `src/main.cpp` → set `WIFI_SSID`, `WIFI_PASS`, and `MQTT_HOST` (use your computer's LAN IP if using docker-compose here).
4. Upload:
```bash
pio run -t upload
pio device monitor
```
## Calibrate soil sensor
- Put probe in **bone-dry** soil → read Serial `soilRaw` → set `SOIL_DRY_RAW`.
- Saturate to field capacity → read `soilRaw` → set `SOIL_WET_RAW`.

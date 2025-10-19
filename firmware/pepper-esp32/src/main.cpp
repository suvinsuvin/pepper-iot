#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// ----------- Pins -----------
#define PIN_SOIL   34
#define PIN_LEAF   35
#define PIN_DHT    4
#define PIN_RELAY  27         // optional: irrigation relay

// ----------- Sensors --------
#define DHTTYPE DHT22
DHT dht(PIN_DHT, DHTTYPE);

// ----------- WiFi / MQTT -----------
// TODO: set these for your network
const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASS = "YOUR_PASS";

// If you use the provided docker-compose, set this to your computer's LAN IP (not 127.0.0.1).
// Example: 192.168.1.50
const char* MQTT_HOST = "192.168.1.50";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_USER = "";          // optional
const char* MQTT_PASSWD = "";        // optional

// Topics (aligned with Node-RED flow)
const char* TOPIC_TELEMETRY = "farm/pepper/telemetry";        // publish JSON
const char* TOPIC_CMD       = "farm/pepper/pepper-1/cmd/#";   // subscribe for commands
// e.g. "farm/pepper/pepper-1/cmd/relay" payload "ON" / "OFF"

const char* NODE_ID = "pepper-1";

WiFiClient wifi;
PubSubClient mqtt(wifi);

unsigned long lastSend = 0;
const unsigned long SEND_MS = 30 * 1000UL;  // 30s

// ---- Calibration (change after testing) ----
// Read your soil sensor RAW when soil is bone-dry and at field capacity (wet).
int SOIL_DRY_RAW = 3500;
int SOIL_WET_RAW = 1800;

float mapSoilToPct(int raw) {
  int a = SOIL_WET_RAW;
  int b = SOIL_DRY_RAW;
  if (a > b) { int t = a; a = b; b = t; } // ensure a < b
  raw = constrain(raw, a, b);
  return 100.0f * (float)(b - raw) / (float)(b - a);
}

void ensureWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi OK");
}

void handleCommand(char* topic, byte* payload, unsigned int len) {
  // Topic example: farm/pepper/pepper-1/cmd/relay
  String t = topic;
  String sPayload;
  sPayload.reserve(len);
  for (unsigned int i=0;i<len;i++) sPayload += (char)payload[i];
  sPayload.trim(); sPayload.toUpperCase();

  if (t.endsWith("/relay")) {
    bool on = (sPayload == "ON" || sPayload == "1");
    digitalWrite(PIN_RELAY, on ? HIGH : LOW);
    Serial.printf("[CMD] Relay -> %s\n", on ? "ON" : "OFF");
  }
}

void ensureMqtt() {
  while (!mqtt.connected()) {
    Serial.print("MQTT connect...");
    if (mqtt.connect(NODE_ID, MQTT_USER, MQTT_PASSWD)) {
      Serial.println("OK");
      mqtt.subscribe(TOPIC_CMD);
    } else {
      Serial.printf("fail rc=%d, retrying in 1s\n", mqtt.state());
      delay(1000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SOIL, INPUT);
  pinMode(PIN_LEAF, INPUT);
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, LOW); // OFF default

  dht.begin();
  ensureWifi();

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(handleCommand);
  ensureMqtt();
}

void loop() {
  ensureWifi();
  if (!mqtt.connected()) ensureMqtt();
  mqtt.loop();

  if (millis() - lastSend >= SEND_MS) {
    float t = dht.readTemperature();
    float rh = dht.readHumidity();
    int soilRaw = analogRead(PIN_SOIL);
    int leafRaw = analogRead(PIN_LEAF);

    float soilPct = mapSoilToPct(soilRaw);
    float leafPct = 100.0f * (float)leafRaw / 4095.0f;

    char payload[256];
    snprintf(payload, sizeof(payload),
      "{\"node\":\"%s\",\"t\":%.2f,\"rh\":%.2f,\"soil\":%.1f,\"leaf\":%.1f}",
      NODE_ID, t, rh, soilPct, leafPct);

    mqtt.publish(TOPIC_TELEMETRY, payload, true);
    Serial.printf("PUB: %s\n", payload);

    lastSend = millis();
  }
}

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "DHT.h"

// --- Konfigurasi 3 DHT ---
#define DHTTYPE DHT22

DHT dht1(15, DHTTYPE); // Ruang1
DHT dht2(2,  DHTTYPE); // Ruang2
DHT dht3(4,  DHTTYPE); // Ruang3

// --- WiFi ---
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// --- MQTT ---
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

const char* topics[] = {
  "talha/ruang1/sensor",
  "talha/ruang2/sensor",
  "talha/ruang3/sensor"
};

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastPublish = 0;
const long publishInterval = 1000; // 1 detik

void setup_wifi() {
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP32ClientTalha")) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 2 seconds");
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht1.begin();
  dht2.begin();
  dht3.begin();
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long now = millis();
  if (now - lastPublish >= publishInterval) {
    lastPublish = now;

    float temp[3], hum[3];
    temp[0] = dht1.readTemperature(); hum[0] = dht1.readHumidity();
    temp[1] = dht2.readTemperature(); hum[1] = dht2.readHumidity();
    temp[2] = dht3.readTemperature(); hum[2] = dht3.readHumidity();

    for(int i=0;i<3;i++){
      if (isnan(temp[i]) || isnan(hum[i])) {
        Serial.print("Failed to read from sensor "); Serial.println(i+1);
        continue;
      }
      // Buat JSON
      StaticJsonDocument<200> doc;
      doc["temperature"] = temp[i];
      doc["humidity"] = hum[i];
      char buffer[200];
      serializeJson(doc, buffer);

      // Publish ke MQTT
      client.publish(topics[i], buffer);
      Serial.print("Published to ");
      Serial.print(topics[i]);
      Serial.print(": ");
      Serial.println(buffer);
      delay(50);
    }
  }
}

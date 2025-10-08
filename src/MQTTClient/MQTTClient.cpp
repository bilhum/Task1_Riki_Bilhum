#include "MQTTClient.h"

MQTTClientHandler* instancePtr = nullptr; // pointer ke instance utama

MQTTClientHandler::MQTTClientHandler(const char* ssid, const char* password, const char* mqttServer, int mqttPort)
: ssid(ssid), password(password), mqttServer(mqttServer), mqttPort(mqttPort), client(wifiClient) {
  instancePtr = this;
}

void MQTTClientHandler::begin(Led *led1, Led *led2) {
  this->led1 = led1;
  this->led2 = led2;

  // Koneksi WiFi
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung!");
  Serial.print("IP: "); Serial.println(WiFi.localIP());

  // MQTT setup
  client.setServer(mqttServer, mqttPort);
  client.setCallback(callback);
}

void MQTTClientHandler::connect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan MQTT...");
    if (client.connect("ESP32Client")) {
      Serial.println("Terhubung ke broker!");
      client.subscribe("esp32/led1");
      client.subscribe("esp32/led2");
    } else {
      Serial.print("Gagal, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void MQTTClientHandler::loop() {
  if (!client.connected()) connect();
  client.loop();
}

void MQTTClientHandler::publish(const char* topic, const char* payload) {
  client.publish(topic, payload);
}

void MQTTClientHandler::callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (int i = 0; i < length; i++) msg += (char)payload[i];

  if (!instancePtr) return;

  if (String(topic) == "esp32/led1") {
    if (msg == "ON") instancePtr->led1->on();
    else instancePtr->led1->off();
  }
  else if (String(topic) == "esp32/led2") {
    if (msg == "ON") instancePtr->led2->on();
    else instancePtr->led2->off();
  }
}

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTSensor/DHTSensor.h"
#include "Ultrasonic/Ultrasonic.h"
#include "Led/Led.h"

// ---------------- WiFi & MQTT ----------------
const char* ssid = "MatadorDev";
const char* password = "bayardulu";
const char* mqtt_server = "192.168.0.125"; // Ganti IP broker kamu

WiFiClient espClient;
PubSubClient client(espClient);

// ---------------- Pin & Objek ----------------
#define DHTPIN 4
#define DHTTYPE DHT11
#define TRIG_PIN 5
#define ECHO_PIN 18
#define LED1_PIN 2
#define LED2_PIN 14

DHTSensor dht(DHTPIN, DHTTYPE);
Ultrasonic ultrasonic(TRIG_PIN, ECHO_PIN);
Led led1(LED1_PIN);
Led led2(LED2_PIN);

// ---------------- Fungsi ----------------
void setup_wifi() {
  Serial.println("Menghubungkan ke WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi tersambung!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* message, unsigned int length) {
  String msg;
  for (int i = 0; i < length; i++) {
    msg += (char)message[i];
  }

  Serial.print("Pesan diterima [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(msg);

  if (String(topic) == "esp32/led1") {
    if (msg == "ON") led1.on();
    else led1.off();
  }

  if (String(topic) == "esp32/led2") {
    if (msg == "ON") led2.on();
    else led2.off();
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan ke MQTT...");
    if (client.connect("ESP32Client")) {
      Serial.println("Terhubung!");
      client.subscribe("esp32/led1");
      client.subscribe("esp32/led2");
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      Serial.println(" mencoba lagi dalam 5 detik...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  ultrasonic.begin();
  led1.begin();
  led2.begin();

  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  static unsigned long lastMsg = 0;
  unsigned long now = millis();

  if (now - lastMsg >= 2000) { // kirim tiap 2 detik
    lastMsg = now;

    float suhu = dht.readTemperature();
    float kelembapan = dht.readHumidity();
    float jarak = ultrasonic.readDistance();

    if (!isnan(suhu)) {
      client.publish("esp32/suhu", String(suhu, 1).c_str());
      Serial.println("Suhu: " + String(suhu, 1));
    }
    if (!isnan(kelembapan)) {
      client.publish("esp32/kelembaban", String(kelembapan, 1).c_str());
      Serial.println("Kelembaban: " + String(kelembapan, 1));
    }
    if (!isnan(jarak)) {
      client.publish("esp32/jarak", String(jarak, 1).c_str());
      Serial.println("Jarak: " + String(jarak, 1));
    }
  }
}

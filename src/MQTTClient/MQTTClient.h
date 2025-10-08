#ifndef MQTTCLIENT_H
#define MQTTCLIENT_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "../Led/Led.h"

class MQTTClientHandler {
  private:
    const char* ssid;
    const char* password;
    const char* mqttServer;
    int mqttPort;

    WiFiClient wifiClient;
    PubSubClient client;
    Led *led1;
    Led *led2;

  public:
    MQTTClientHandler(const char* ssid, const char* password, const char* mqttServer, int mqttPort);
    void begin(Led *led1, Led *led2);
    void loop();
    void publish(const char* topic, const char* payload);

  private:
    void connect();
    static void callback(char* topic, byte* payload, unsigned int length);
};

#endif

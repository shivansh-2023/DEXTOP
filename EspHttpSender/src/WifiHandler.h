#ifndef WIFI_HANDLER_H
#define WIFI_HANDLER_H

#include <Arduino.h>
#ifdef ESP32
#include <WiFi.h>
#else
#include <ESP8266WiFi.h>
#endif

class WifiHandler {
private:
    const char* ssid;
    const char* password;
    unsigned long lastReconnectAttempt;
    const unsigned long reconnectInterval = 5000;

public:
    WifiHandler(const char* ssid, const char* password);
    void begin();
    void update(); // Handles auto-reconnect logic
    bool isConnected();
};

#endif

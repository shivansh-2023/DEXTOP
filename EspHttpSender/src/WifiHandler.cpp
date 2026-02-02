#include "WifiHandler.h"

WifiHandler::WifiHandler(const char* ssid, const char* password)
    : ssid(ssid), password(password), lastReconnectAttempt(0) {}

void WifiHandler::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    Serial.println("[WiFi] Connecting to " + String(ssid) + "...");
}

void WifiHandler::update() {
    // Check connection status
    if (WiFi.status() != WL_CONNECTED) {
        unsigned long currentMillis = millis();
        // Non-blocking reconnect timer
        if (currentMillis - lastReconnectAttempt >= reconnectInterval) {
            lastReconnectAttempt = currentMillis;
            Serial.println("[WiFi] Connection lost. Reconnecting...");
            WiFi.disconnect();
            WiFi.reconnect();
        }
    }
}

bool WifiHandler::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

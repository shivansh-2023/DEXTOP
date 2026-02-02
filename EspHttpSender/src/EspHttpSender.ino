#include <Arduino.h>

// Include local modules
#include "WifiHandler.h"
#include "DataQueue.h"
#include "HttpSender.h"

// --- Configuration ---
const char* SSID = "YOUR_WIFI_SSID";
const char* PASS = "YOUR_WIFI_PASSWORD";
const char* URL  = "http://your-server.com/api";

// --- Module Instantiation ---
WifiHandler wifi(SSID, PASS);
DataQueue queue;
HttpSender sender(&wifi, &queue, URL);

// --- Global State ---
unsigned long lastGenTime = 0;
int counter = 0;

void setup() {
    Serial.begin(115200);
    // Short delay to allow Serial to stabilize, not critical for logic
    delay(1000); 
    
    Serial.println("\n[System] Starting ESP HTTP Sender...");
    wifi.begin();
}

void loop() {
    // 1. Update Modules (Non-blocking state machines)
    wifi.update();
    sender.update();

    // 2. Generate Data Every 5s
    // Using millis() for non-blocking timing to ensure loop responsiveness
    if (millis() - lastGenTime >= 5000) {
        lastGenTime = millis();
        counter++;
        
        // Construct JSON Payload
        String payload = "{\"device_id\":\"chotu_001\",\"counter\":" + String(counter) + "}";
        Serial.println("\n[Main] New Data Generated: " + payload);
        
        // Hand off to sender (Handles sending or queuing internally)
        sender.send(payload);
    }
}

#ifndef HTTP_SENDER_H
#define HTTP_SENDER_H

#include <Arduino.h>
#ifdef ESP32
#include <HTTPClient.h>
#else
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#endif

// Include local headers (Flat structure)
#include "WifiHandler.h"
#include "DataQueue.h"

class HttpSender {
private:
    WifiHandler* wifiHandler;
    DataQueue* dataQueue;
    const char* serverUrl;
    
    // Retry Timing State
    unsigned long lastRetryTime;
    const unsigned long retryInterval = 2000; // Retry every 2 seconds

    // Internal helper to perform the actual HTTP POST
    bool sendPayload(String payload);

public:
    HttpSender(WifiHandler* wifi, DataQueue* queue, const char* url);
    
    // Called in loop() to handle retries
    void update(); 
    
    // Public API to send new data
    void send(String payload); 
};

#endif

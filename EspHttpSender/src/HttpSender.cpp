#include "HttpSender.h"

HttpSender::HttpSender(WifiHandler* wifi, DataQueue* queue, const char* url) {
    this->wifiHandler = wifi;
    this->dataQueue = queue;
    this->serverUrl = url;
    this->lastRetryTime = 0;
}

bool HttpSender::sendPayload(String payload) {
    // Fail fast if no Wi-Fi
    if (!wifiHandler->isConnected()) {
        return false;
    }

    WiFiClient client;
    HTTPClient http;

    Serial.print("[HTTP] Sending... ");

    // Initialize HTTP
    http.begin(client, serverUrl);
    
    // Set timeout to 3000ms to prevent blocking the loop for too long
    // Standard timeout is often 30s+, which is unacceptable.
    http.setTimeout(3000); 
    
    http.addHeader("Content-Type", "application/json");

    // Execute POST
    int httpResponseCode = http.POST(payload);
    
    bool success = false;
    if (httpResponseCode > 0) {
        if (httpResponseCode == 200 || httpResponseCode == 201) {
             Serial.println("Success (" + String(httpResponseCode) + ")");
             success = true;
        } else {
             Serial.println("Error (" + String(httpResponseCode) + ")");
        }
    } else {
        Serial.print("Failed (Err: ");
        Serial.print(httpResponseCode);
        Serial.println(")");
    }

    http.end();
    return success;
}

void HttpSender::send(String payload) {
    // Strategy: Immediate Send if possible, otherwise Queue.
    
    // Condition: Queue must be empty to send new data immediately. 
    // If queue has old data, we must queue the new data to preserve order.
    if (dataQueue->isEmpty() && wifiHandler->isConnected()) {
        if (!sendPayload(payload)) {
            Serial.println("[HTTP] Immediate send failed. Queuing data.");
            dataQueue->push(payload);
        }
    } else {
        // Network offline OR Queue has pending data
        if (!wifiHandler->isConnected()) {
             Serial.println("[HTTP] Offline. Queuing data.");
        } else {
             Serial.println("[HTTP] Queue busy. Appending to queue.");
        }
        dataQueue->push(payload);
    }
}

void HttpSender::update() {
    // Retry Logic: Periodically drain the queue if connected
    if (!dataQueue->isEmpty() && wifiHandler->isConnected()) {
        unsigned long currentMillis = millis();
        if (currentMillis - lastRetryTime >= retryInterval) {
            lastRetryTime = currentMillis;
            
            // Critical: Peek first, then try send, then remove ONLY if success.
            // This guarantees zero data loss.
            String payload = dataQueue->peek(); 
            
            if (payload.length() > 0) {
                 Serial.print("[Retry] Retrying queued item... ");
                 if (sendPayload(payload)) {
                     // Confirmed sent, safe to remove
                     dataQueue->remove(); 
                 } else {
                     // Failed, leave in queue to retry next cycle
                 }
            }
        }
    }
}

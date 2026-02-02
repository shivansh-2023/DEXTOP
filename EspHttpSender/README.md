# ESP32/ESP8266 HTTP Data Sender Module

A production-ready, non-blocking firmware module for reliable data transmission using the Arduino framework.

## 📂 Project Structure
```
EspHttpSender/
├── README.md               # Documentation
└── src/
    ├── EspHttpSender.ino   # Main entry point (Initialization only)
    ├── HttpSender.h        # HTTP Logic, Retry Timing, & Manager
    ├── HttpSender.cpp
    ├── WifiHandler.h       # Wi-Fi Connection & Auto-reconnect
    ├── WifiHandler.cpp
    ├── DataQueue.h         # FIFO Buffer for offline data
    └── DataQueue.cpp
```

## 🚀 Key Features

### 1. ⏱️ Non-Blocking Architecture
The system completely avoids `delay()`. All timing is handled by `millis()` state machines.
- **Wi-Fi**: The `WifiHandler::update()` method checks connection status significantly without blocking code execution.
- **HTTP**: Uses a configurable `timeout` (3000ms) to ensure server issues don't freeze the device.
- **Main Loop**: Payload generation happens on a non-blocking 5-second timer.

### 2. 🛡️ Resilience (Retry & Buffering)
- **Automatic Queuing**: If Wi-Fi is disconnected or the server fails, data is automatically stored in a memory-efficient `DataQueue` (FIFO).
- **Smart Retry**: The system attempts to resend queued data every 2 seconds when connectivity is restored.
- **Data Integrity**: Messages are only removed from the queue *after* a confirmed successful HTTP 200/201 response (`Peek` -> `Send` -> `Remove`), ensuring no data loss during transient failures.

## 🛠️ How to Build & Run
1.  **Open**: Open `src/EspHttpSender.ino` in the Arduino IDE (or VS Code with PlatformIO).
2.  **Configure**: Edit the following constants in `EspHttpSender.ino`:
    ```cpp
    const char* SSID = "YOUR_WIFI_SSID";
    const char* PASS = "YOUR_WIFI_PASSWORD";
    const char* URL  = "http://your-server.com/api";
    ```
3.  **Upload**: Select your board (ESP32 Dev Module or NodeMCU) and port, then upload.
4.  **Monitor**: Open Serial Monitor at **115200 baud**.

## ✅ Verification Checklist
- [x] **Separation of Concerns**: Network, Storage, and Logic are strictly separated.
- [x] **Non-Blocking**: Zero `delay()` calls in the main loop.
- [x] **Resilient**: Auto-reconnects Wi-Fi; Buffers data when offline.
- [x] **Memory Safe**: Queue size is bounded (Max 20 items) to prevent RAM exhaustion.
- [x] **Clean**: Minimal `loop()` keeping the main application logic uncluttered.

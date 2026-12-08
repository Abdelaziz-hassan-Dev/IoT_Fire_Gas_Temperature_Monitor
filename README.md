# IoT Fire, Gas & Temperature Monitoring Module

![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![RTOS](https://img.shields.io/badge/RTOS-FreeRTOS-orange)
![Build](https://img.shields.io/badge/Tool-PlatformIO-brightgreen)

An **ESP32** environmental hazard monitoring module built as a Computer Engineering graduation project. It continuously monitors **temperature, humidity, flame, and gas/smoke**, pushes real-time updates to a **Firebase-synced web dashboard**, logs historical readings to **Google Sheets**, and dispatches non-blocking **Telegram alerts** on critical events — with **HTTPS Over-the-Air (OTA)** firmware updates.

> **Scope note:** This V1 hardware module **monitors hazards and dispatches real-time alerts**; it does not include relay actuation or mains power cut-off.

![System Architecture](assets/system_architecture.png)

---

## Key Engineering Features

* **Multi-Sensor Hazard Detection:**
  * **DHT22:** Ambient temperature & relative humidity monitoring against configurable high-threshold limits.
  * **IR Flame Sensor:** Active-LOW optical flame detection.
  * **MQ-2 Gas / Smoke Sensor:** Active-LOW combustible gas leak and smoke detection.
* **Dual-Core FreeRTOS Architecture:**
  * Sensor polling and Firebase live-state updates run on Core 1 without blocking on slow HTTPS requests.
  * `TelegramTask` and `LoggingTask` are pinned to **Core 0** (`xTaskCreatePinnedToCore`) and fed via non-blocking FreeRTOS queues (`telegramQueue`, `loggingQueue`), preventing network latency or Google Apps Script redirects from stalling hazard detection.
  * Per-hazard cooldown timers prevent Telegram notification flooding during sustained events.
* **HTTPS Over-the-Air (OTA) Firmware Updates:**
  * On boot, the ESP32 queries a remote `version.json` manifest over HTTPS, notifies the operator via Telegram when a newer release is available, streams `firmware.bin` (handling GitHub CDN redirects), flashes the OTA partition, and reboots automatically.
* **Real-Time Web Dashboard & Dual Cloud Logging:**
  * **Firebase Realtime Database:** `/sensor` node updates live dashboard state; `/history` node stores NTP-timestamped records (`pool.ntp.org`).
  * **Google Sheets (Apps Script):** Appends structured long-term logs (`temp`, `hum`, `fire`, `gas`).

![Dashboard Preview](assets/dashboard_live_view.png)

---

## Hardware Components

| Component | Interface / Pin | Role |
| :--- | :--- | :--- |
| **ESP32 DevKit V1** | Dual-core MCU + Wi-Fi | Main controller & FreeRTOS runtime |
| **DHT22** | Digital GPIO (`DHTPIN`, e.g. D27) | Temperature & humidity sensing |
| **IR Flame Sensor** | Digital GPIO (`FLAME_PIN`, Active-LOW) | Flame detection |
| **MQ-2 Gas Sensor** | Digital GPIO (`GAS_PIN`, Active-LOW) | Gas leak & smoke detection |

![Wiring Diagram](assets/wiring_diagram.jpg)

---

## Firmware Logic

![System Flowchart](assets/system_flowchart.svg)

---

## Project Structure

```text
IoT_Fire_Gas_Temperature_Monitor/
├── data/                          # Static Web Dashboard (HTML/CSS/JS synced with Firebase RTDB)
│   ├── index.html
│   ├── script.js
│   └── style.css
├── google_script/                 # Google Apps Script webhook for Google Sheets logging
│   └── code.gs
├── include/
│   ├── config_example.h           # Template for Wi-Fi, pin, threshold, Cloud & OTA settings
│   ├── cloud_manager.h            # Google Sheets HTTPS logging & Core-0 loggingTask
│   ├── firebase_manager.h         # Firebase RTDB live (/sensor) & historical (/history) sync
│   ├── ota_manager.h              # HTTPS version check & streaming OTA flash update
│   ├── rtos_queues.h              # FreeRTOS queue handles & SensorLog_t struct
│   ├── sensor_manager.h           # DHT22, IR Flame, and MQ-2 Gas driver interface
│   └── telegram_manager.h         # Cooldown logic, queue producer, & Core-0 telegramTask
├── src/
│   ├── main.cpp                   # Wi-Fi/NTP init, Core-0 task creation, & non-blocking main loop
│   ├── cloud_manager.cpp
│   ├── firebase_manager.cpp
│   ├── ota_manager.cpp
│   ├── rtos_queues.cpp
│   ├── sensor_manager.cpp
│   └── telegram_manager.cpp
├── assets/                        # Architecture, wiring, flowchart, and dashboard screenshots
├── firmware.bin                   # Compiled firmware binary for OTA deployment
├── platformio.ini                 # PlatformIO environment & library dependencies
└── version.json                   # Remote OTA version manifest
```

---

## Setup & Configuration

### 1. Firmware (`ESP32` / PlatformIO)
1. Copy `include/config_example.h` to `include/config.h` (`config.h` is git-ignored).
2. Fill in your Wi-Fi credentials, GPIO pins, alert thresholds, Firebase keys, Telegram Bot token/chat ID, Google Apps Script URL, and OTA `version.json` URL.
3. Build and flash via PlatformIO (`pio run --target upload`) and monitor serial output at `115200` baud.

### 2. Google Sheets Webhook
1. Create a Google Sheet and open **Extensions → Apps Script**.
2. Paste `google_script/code.gs`, set your `SPREADSHEET_ID`, deploy as a **Web App** (`Anyone` access), and paste the deployment URL into `G_SCRIPT_URL` in `include/config.h`.

### 3. Web Dashboard (`data/`)
1. Open `data/script.js` and insert your Firebase Web App configuration keys.
2. Host the static `data/` folder (e.g., Netlify, GitHub Pages, or locally) to view live readings and historical charts synced with Firebase RTDB.

---

## Live Demo

[![Watch the Demo](assets/demo_thumbnail.jpg)](https://youtube.com/shorts/E3eaTCnOFkE)

---

## Author

**Abdelaziz Hassan** — Computer Engineering (2026), Altınbaş University, Istanbul.

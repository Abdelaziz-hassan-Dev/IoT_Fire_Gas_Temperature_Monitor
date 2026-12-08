#ifndef CONFIG_EXAMPLE_H
#define CONFIG_EXAMPLE_H

// Copy this file to include/config.h and fill in your credentials.

// --- Wi-Fi ---
#define WIFI_SSID           "YOUR_WIFI_SSID"
#define WIFI_PASSWORD       "YOUR_WIFI_PASSWORD"

// --- Sensor Pins & Type ---
#define DHTPIN              27
#define DHTTYPE             DHT22
#define FLAME_PIN           14
#define GAS_PIN             26

// --- Thresholds & Intervals (ms) ---
#define TEMP_HIGH_LIMIT     45.0f
#define HUM_HIGH_LIMIT      80.0f
#define LOG_INTERVAL        60000UL
#define FLAME_COOLDOWN      30000UL
#define GAS_COOLDOWN        30000UL
#define ALARM_COOLDOWN      60000UL

// --- Firebase Realtime Database ---
#define API_KEY             "YOUR_FIREBASE_API_KEY"
#define DATABASE_URL        "https://your-project-id-default-rtdb.firebaseio.com/"

// --- Telegram Bot ---
#define BOT_TOKEN           "YOUR_TELEGRAM_BOT_TOKEN"
#define CHAT_ID             "YOUR_TELEGRAM_CHAT_ID"

// --- Google Apps Script Webhook ---
#define G_SCRIPT_URL        "https://script.google.com/macros/s/YOUR_DEPLOYMENT_ID/exec"

// --- HTTPS OTA Update ---
#define CURRENT_VERSION     "4.3.1"
#define VERSION_JSON_URL    "https://raw.githubusercontent.com/Abdelaziz-hassan-Dev/IoT_Fire_Gas_Temperature_Monitor/main/version.json"

#endif

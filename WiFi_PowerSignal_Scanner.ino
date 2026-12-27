/*
 * =========================================================
 * 3X0C3T - WIFI POWER SIGNAL SCANNER
 * =========================================================
 */

#include <WiFi.h>
#include <ArduinoJson.h>

#include "WiFiConfig.h"
#include "Settings.h"

#include "WiFiScanner.h"
#include "SignalMonitor.h"
#include "RoomManager.h"
#include "MeasurementManager.h"
#include "StorageManager.h"

WiFiScanner scanner;

RoomManager roomManager;

MeasurementManager measurementManager;

StorageManager storageManager;

String selectedBSSID = "";
String selectedSSID = "";

int selectedRSSI = -100;
int selectedChannel = 0;

bool continuousScan = false;

unsigned long scanInterval = DEFAULT_SCAN_INTERVAL * 1000UL;
unsigned long lastScan = 0;

#include "WebServerManager.h"

// =========================================================
// WIFI CONNECTION
// =========================================================

bool connectWiFi() {

    WiFi.mode(WIFI_STA);

    WiFi.setSleep(false);

    WiFi.setAutoReconnect(true);

#ifdef WIFI_SSID_1

    WiFi.begin(WIFI_SSID_1, WIFI_PASSWORD_1);

    Serial.println("[WIFI] Connecting to network 1...");

    unsigned long start = millis();

    while (WiFi.status() != WL_CONNECTED && millis() - start < 5000) {
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) return true;

#endif

#ifdef WIFI_SSID_2

    WiFi.disconnect();

    WiFi.begin(WIFI_SSID_2, WIFI_PASSWORD_2);

    Serial.println("[WIFI] Connecting to network 2...");

    unsigned long start2 = millis();

    while (WiFi.status() != WL_CONNECTED && millis() - start2 < 5000) {
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) return true;

#endif

    return WiFi.status() == WL_CONNECTED;
}

// =========================================================
// PERFORM SCAN
// =========================================================

void performScan() {

    if (selectedBSSID.length() == 0) {

        Serial.println("[SCAN] No network selected");

        return;
    }

    if (!scanner.scan()) {

        Serial.println("[SCAN] Failed");

        return;
    }

    bool found = false;

    for (auto &network : scanner.networks) {

        if (network.bssid.equalsIgnoreCase(selectedBSSID)) {

            selectedRSSI = network.rssi;
            selectedChannel = network.channel;
            selectedSSID = network.ssid;

            found = true;

            break;
        }
    }

    if (!found) {

        Serial.println("[SCAN] Selected network not found");

        selectedRSSI = -100;

        return;
    }

    String room = "Default";

    if (roomManager.rooms.size() > 0) {
        room = roomManager.rooms[0];
    }

    measurementManager.add(
        room,
        selectedSSID,
        selectedBSSID,
        selectedRSSI,
        selectedChannel,
        SignalMonitor::quality(selectedRSSI)
    );

    lastScan = millis();

    Serial.printf("[SCAN] %s | %d dBm\n",
                  selectedSSID.c_str(),
                  selectedRSSI);
}

// =========================================================
// SETUP
// =========================================================

void setup() {

    Serial.begin(SERIAL_BAUDRATE);

    delay(1000);

    Serial.println();
    Serial.println("====================================");
    Serial.println(" 3X0C3T WIFI POWER SIGNAL SCANNER");
    Serial.println("====================================");

    storageManager.begin();

    if (!connectWiFi()) {

        Serial.println("[WIFI] Connection failed");

    } else {

        Serial.println("[WIFI] Connected");

        Serial.print("[WIFI] IP: ");

        Serial.println(WiFi.localIP());
    }

    setupWebServer();

    Serial.println("[HTTP] Server started");

}

// =========================================================
// LOOP
// =========================================================

void loop() {

    handleWebServer();

    if (WiFi.status() != WL_CONNECTED) {

        static unsigned long lastReconnect = 0;

        if (millis() - lastReconnect >= 5000) {

            lastReconnect = millis();

            connectWiFi();
        }

    }

    if (continuousScan &&
        WiFi.status() == WL_CONNECTED &&
        millis() - lastScan >= scanInterval) {

        performScan();
    }

}

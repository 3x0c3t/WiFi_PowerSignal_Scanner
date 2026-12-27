#pragma once

#include <WebServer.h>
#include <ArduinoJson.h>

#include "HTML.h"
#include "CSS.h"
#include "JS.h"

#include "WiFiScanner.h"
#include "SignalMonitor.h"
#include "RoomManager.h"
#include "MeasurementManager.h"
#include "StorageManager.h"

extern WiFiScanner scanner;
extern RoomManager roomManager;
extern MeasurementManager measurementManager;
extern StorageManager storageManager;

extern String selectedBSSID;
extern String selectedSSID;
extern int selectedRSSI;
extern int selectedChannel;
extern bool continuousScan;
extern unsigned long scanInterval;
extern unsigned long lastScan;

WebServer server(WEB_SERVER_PORT);

void performScan();

String escapeJSON(String value) {

    value.replace("\\", "\\\\");
    value.replace("\"", "\\\"");
    value.replace("\n", "\\n");
    value.replace("\r", "");

    return value;
}

void setupWebServer() {

    server.on("/", HTTP_GET, []() {
        server.send_P(200, "text/html", HTML_PAGE);
    });

    server.on("/style.css", HTTP_GET, []() {
        server.send_P(200, "text/css", CSS_STYLE);
    });

    server.on("/app.js", HTTP_GET, []() {
        server.send_P(200, "application/javascript", JS_SCRIPT);
    });

    server.on("/api/networks", HTTP_GET, []() {

        scanner.scan();

        JsonDocument doc;

        for (auto &n : scanner.networks) {

            JsonObject item = doc.add<JsonObject>();

            item["ssid"] = n.ssid;
            item["bssid"] = n.bssid;
            item["rssi"] = n.rssi;
            item["channel"] = n.channel;
        }

        String output;

        serializeJson(doc, output);

        server.send(200, "application/json", output);
    });

    server.on("/api/scan", HTTP_POST, []() {

        performScan();

        server.send(200, "application/json", "{\"success\":true}");
    });

    server.on("/api/start", HTTP_POST, []() {

        if (server.hasArg("plain")) {

            JsonDocument doc;

            if (deserializeJson(doc, server.arg("plain")) == DeserializationError::Ok) {

                int interval = doc["interval"] | DEFAULT_SCAN_INTERVAL;

                interval = constrain(interval, MIN_SCAN_INTERVAL, MAX_SCAN_INTERVAL);

                scanInterval = interval * 1000UL;
            }
        }

        continuousScan = true;

        performScan();

        server.send(200, "application/json", "{\"running\":true}");
    });

    server.on("/api/stop", HTTP_POST, []() {

        continuousScan = false;

        server.send(200, "application/json", "{\"running\":false}");
    });

    server.on("/api/rooms", HTTP_GET, []() {

        JsonDocument doc;

        for (auto &room : roomManager.rooms) {
            doc.add(room);
        }

        String output;

        serializeJson(doc, output);

        server.send(200, "application/json", output);
    });

    server.on("/api/rooms", HTTP_POST, []() {

        JsonDocument doc;

        if (deserializeJson(doc, server.arg("plain"))) {
            server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
            return;
        }

        String name = doc["name"] | "";

        bool result = roomManager.add(name);

        server.send(result ? 200 : 400,
                    "application/json",
                    result ? "{\"success\":true}" : "{\"success\":false}");
    });

    server.on("/api/status", HTTP_GET, []() {

        int total = measurementManager.count();

        long sum = 0;

        for (auto &m : measurementManager.measurements) {
            sum += m.rssi;
        }

        int average = total ? sum / total : 0;

        JsonDocument doc;

        doc["running"] = continuousScan;
        doc["ssid"] = selectedSSID;
        doc["rssi"] = selectedRSSI;
        doc["quality"] = SignalMonitor::quality(selectedRSSI);
        doc["status"] = SignalMonitor::status(selectedRSSI);
        doc["count"] = total;
        doc["average"] = average;

        String output;

        serializeJson(doc, output);

        server.send(200, "application/json", output);
    });

    server.on("/api/history", HTTP_GET, []() {

        JsonDocument doc;

        for (auto &m : measurementManager.measurements) {

            JsonObject item = doc.add<JsonObject>();

            item["timestamp"] = m.timestamp;
            item["room"] = m.room;
            item["ssid"] = m.ssid;
            item["bssid"] = m.bssid;
            item["rssi"] = m.rssi;
            item["channel"] = m.channel;
            item["quality"] = m.quality;
        }

        String output;

        serializeJson(doc, output);

        server.send(200, "application/json", output);
    });

    server.on("/api/export", HTTP_GET, []() {

        String csv = "Timestamp,Room,SSID,BSSID,RSSI,Channel,Quality\n";

        for (auto &m : measurementManager.measurements) {

            csv += String(m.timestamp) + ",";
            csv += "\"" + m.room + "\",";
            csv += "\"" + m.ssid + "\",";
            csv += m.bssid + ",";
            csv += String(m.rssi) + ",";
            csv += String(m.channel) + ",";
            csv += String(m.quality) + "\n";
        }

        server.sendHeader("Content-Disposition",
                          "attachment; filename=wifi_measurements.csv");

        server.send(200, "text/csv", csv);
    });

    server.on("/api/clear", HTTP_POST, []() {

        measurementManager.clear();

        server.send(200, "application/json", "{\"success\":true}");
    });

    server.begin();

}

void handleWebServer() {
    server.handleClient();
}

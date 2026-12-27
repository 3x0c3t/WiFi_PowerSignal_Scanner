#pragma once

#include <vector>

struct Measurement {

    unsigned long timestamp;

    String room;
    String ssid;
    String bssid;

    int rssi;
    int channel;
    int quality;
};

class MeasurementManager {

public:

    std::vector<Measurement> measurements;

    void add(String room, String ssid, String bssid,
             int rssi, int channel, int quality) {

        if (measurements.size() >= MAX_MEASUREMENTS) {
            measurements.erase(measurements.begin());
        }

        Measurement m;

        m.timestamp = millis();
        m.room = room;
        m.ssid = ssid;
        m.bssid = bssid;
        m.rssi = rssi;
        m.channel = channel;
        m.quality = quality;

        measurements.push_back(m);
    }

    void clear() {
        measurements.clear();
    }

    size_t count() {
        return measurements.size();
    }

};

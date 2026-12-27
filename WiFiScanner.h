#pragma once

#include <WiFi.h>
#include <vector>

struct NetworkInfo {
    String ssid;
    String bssid;
    int32_t rssi;
    int32_t channel;
    wifi_auth_mode_t encryption;
};

class WiFiScanner {

public:

    std::vector<NetworkInfo> networks;

    bool scan() {

        networks.clear();

        int count = WiFi.scanNetworks(false, true);

        if (count < 0) return false;

        for (int i = 0; i < count; i++) {

            NetworkInfo network;

            network.ssid = WiFi.SSID(i);
            network.bssid = WiFi.BSSIDstr(i);
            network.rssi = WiFi.RSSI(i);
            network.channel = WiFi.channel(i);
            network.encryption = WiFi.encryptionType(i);

            networks.push_back(network);
        }

        WiFi.scanDelete();

        return true;
    }

    int size() {
        return networks.size();
    }

    NetworkInfo get(int index) {
        return networks[index];
    }
};

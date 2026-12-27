#pragma once

#include <LittleFS.h>

class StorageManager {

public:

    bool begin() {
        return LittleFS.begin(true);
    }

    bool saveCSV(String content) {

        File file = LittleFS.open("/measurements.csv", "w");

        if (!file) return false;

        file.print(content);

        file.close();

        return true;
    }

    String readCSV() {

        File file = LittleFS.open("/measurements.csv", "r");

        if (!file) return "";

        String content = file.readString();

        file.close();

        return content;
    }

};

#pragma once

class SignalMonitor {

public:

    static int quality(int rssi) {

        if (rssi <= -100) return 0;
        if (rssi >= -50) return 100;

        return 2 * (rssi + 100);
    }

    static String status(int rssi) {

        if (rssi >= -50) return "Excellent";
        if (rssi >= -60) return "Good";
        if (rssi >= -70) return "Average";
        if (rssi >= -80) return "Weak";

        return "Very weak";
    }
};

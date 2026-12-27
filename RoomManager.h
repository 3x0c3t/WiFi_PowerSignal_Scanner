#pragma once

#include <vector>

class RoomManager {

public:

    std::vector<String> rooms;

    RoomManager() {
        rooms.push_back("Default");
    }

    bool add(String name) {

        name.trim();

        if (name.length() == 0) return false;

        for (auto &room : rooms) {
            if (room.equalsIgnoreCase(name)) return false;
        }

        rooms.push_back(name);

        return true;
    }

    void remove(String name) {

        if (name == "Default") return;

        for (size_t i = 0; i < rooms.size(); i++) {

            if (rooms[i] == name) {
                rooms.erase(rooms.begin() + i);
                return;
            }
        }
    }

};

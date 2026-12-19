#pragma once
#include "Entity.h"
#include <string>
using namespace std;

class ParkingSpace : public Entity {
private:
    string zone;
    bool available;   // true = Available, false = Occupied

public:
    ParkingSpace(int id, const string& spaceZone)
        : Entity(id), zone(spaceZone), available(true) {
    }

    string getZone() const {
        return zone;
    }

    bool isAvailable() const {
        return available;
    }
    void setAvailable(bool value) { available = value; }

    bool isValid() const {
        return id > 0 && zone != "";
    }

    // Returns false if the space is already occupied
    bool markOccupied() {
        if (available == false) {
            return false;
        }
        available = false;
        return true;
    }

    // Returns false if the space is already available
    bool markAvailable() {
        if (available == true) {
            return false;
        }
        available = true;
        return true;
    }

    string describe() const override {
        string text = "Occupied";
        if (available) {
            text = "Available";
        }
        return "Space #" + to_string(id) + " | Zone: " + zone + " | Status: " + text;
    }

    virtual ~ParkingSpace() {}
};

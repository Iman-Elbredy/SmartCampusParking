#pragma once
#include "BaseController.h"
#include "ParkingSpace.h"
#include "Gate.h"
#include "ParkingView.h"
using namespace std;

const int MAX_SPACES = 100;
const int MAX_GATES = 10;

class ParkingController : public BaseController {
private:
    ParkingSpace* spaces[MAX_SPACES];
    Gate* gates[MAX_GATES];
    int spaceCount;
    int gateCount;
    ParkingView view;

public:
    ParkingController() {
        spaceCount = 0;
        gateCount = 0;
    }

    bool addSpace(ParkingSpace* s) {
        if (s == nullptr || s->isValid() == false) {
            view.showMessage("Failed: invalid parking space.");
            return false;
        }
        if (spaceCount >= MAX_SPACES) {
            view.showMessage("Failed: no room for more spaces.");
            return false;
        }
        if (findSpace(s->getId()) != nullptr) {
            view.showMessage("Failed: space #" + to_string(s->getId()) + " already exists.");
            return false;
        }
        spaces[spaceCount] = s;
        spaceCount++;
        return true;
    }

    bool addGate(Gate* g) {
        if (g == nullptr || g->isValid() == false) {
            view.showMessage("Failed: invalid gate.");
            return false;
        }
        if (gateCount >= MAX_GATES) {
            view.showMessage("Failed: no room for more gates.");
            return false;
        }
        if (findGate(g->getId()) != nullptr) {
            view.showMessage("Failed: gate #" + to_string(g->getId()) + " already exists.");
            return false;
        }
        gates[gateCount] = g;
        gateCount++;
        return true;
    }

    ParkingSpace* findSpace(int id) const {
        for (int i = 0; i < spaceCount; i++) {
            if (spaces[i]->getId() == id) {
                return spaces[i];
            }
        }
        return nullptr;
    }

    Gate* findGate(int id) const {
        for (int i = 0; i < gateCount; i++) {
            if (gates[i]->getId() == id) {
                return gates[i];
            }
        }
        return nullptr;
    }

    int getAvailableCount() const {
        int count = 0;
        for (int i = 0; i < spaceCount; i++) {
            if (spaces[i]->isAvailable()) {
                count++;
            }
        }
        return count;
    }

    void showAvailability() const {
        for (int i = 0; i < spaceCount; i++) {
            view.displaySpace(*spaces[i]);
        }
        view.showMessage("Available spaces: " + to_string(getAvailableCount()) +
            " / " + to_string(spaceCount));
    }

    // Takes the first available space and marks it occupied
    bool allocateSpace() {
        for (int i = 0; i < spaceCount; i++) {
            if (spaces[i]->isAvailable()) {
                spaces[i]->markOccupied();
                view.showMessage("Allocated space #" + to_string(spaces[i]->getId()));
                return true;
            }
        }
        view.showMessage("No available space.");
        return false;
    }

    bool occupySpace(int spaceId) {
        ParkingSpace* s = findSpace(spaceId);
        if (s == nullptr || s->markOccupied() == false) {
            view.showMessage("Failed: cannot occupy space #" + to_string(spaceId));
            return false;
        }
        return true;
    }

    bool freeSpace(int spaceId) {
        ParkingSpace* s = findSpace(spaceId);
        if (s == nullptr || s->markAvailable() == false) {
            view.showMessage("Failed: cannot free space #" + to_string(spaceId));
            return false;
        }
        return true;
    }

    bool openGate(int gateId) {
        Gate* g = findGate(gateId);
        if (g == nullptr) {
            view.showMessage("Failed: gate #" + to_string(gateId) + " not found.");
            return false;
        }
        g->open();
        view.showMessage("Open signal sent to gate #" + to_string(gateId));
        return true;
    }

    bool closeGate(int gateId) {
        Gate* g = findGate(gateId);
        if (g == nullptr) {
            view.showMessage("Failed: gate #" + to_string(gateId) + " not found.");
            return false;
        }
        g->close();
        view.showMessage("Close signal sent to gate #" + to_string(gateId));
        return true;
    }

    // Opens the gate only if the permit is active, a space is free, and the gate exists.
    // Otherwise it sends a close signal. Returns true if the car may enter.
    bool processEntry(int gateId, bool permitActive) {
        if (permitActive == true && getAvailableCount() > 0 && findGate(gateId) != nullptr) {
            allocateSpace();
            return openGate(gateId);
        }
        closeGate(gateId);
        return false;
    }

    void showSpace(const ParkingSpace& s) const {
        view.displaySpace(s);
    }

    void showGate(const Gate& g) const {
        view.displayGate(g);
    }

    // Used by ParkingStorage to go through the lists
    ParkingSpace* getSpaceAt(int index) const {
        return spaces[index];
    }
    Gate* getGateAt(int index) const {
        return gates[index];
    }

    int getCount() const override {
        return spaceCount;
    }
    int getGateCount() const {
        return gateCount;
    }

    ~ParkingController() {
        for (int i = 0; i < spaceCount; i++) {
            delete spaces[i];
        }
        for (int i = 0; i < gateCount; i++) {
            delete gates[i];
        }
    }
};

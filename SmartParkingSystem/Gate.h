#pragma once
#include "Entity.h"
#include <string>
using namespace std;

class Gate : public Entity {
private:
    string location;
    bool opened;   // true = Open, false = Closed

public:
    Gate(int id, const string& gateLocation)
        : Entity(id), location(gateLocation), opened(false) {
    }

    string getLocation() const {
        return location;
    }

    bool isOpen() const {
        return opened;
    }
    void setOpen(bool value) { opened = value; }

    bool isValid() const {
        return id > 0 && location != "";
    }

    void open() { opened = true; }
    void close() { opened = false; }

    string describe() const override {
        string text = "Closed";
        if (opened) {
            text = "Open";
        }
        return "Gate #" + to_string(id) + " | Location: " + location + " | State: " + text;
    }

    virtual ~Gate() {}
};

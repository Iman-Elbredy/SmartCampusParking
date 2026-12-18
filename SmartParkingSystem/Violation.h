#pragma once
#include "Entity.h"
#include <string>
using namespace std;

class Violation : public Entity {
private:
    string vehiclePlate;
    string violationType;
    string details;
    string status;

public:
    Violation(int id, const string& plate, const string& type, const string& det)
        : Entity(id), vehiclePlate(plate), violationType(type), details(det), status("Recorded") {
    }

    string getVehiclePlate() const { 
        return vehiclePlate;
    }
    string getViolationType() const { 
        return violationType;
    }
    string getDetails() const { 
        return details;
    }
    string getStatus() const { 
        return status; 
    }
    void setStatus(const string& s) { status = s; }

    bool isValid() const {
        return !vehiclePlate.empty() && !violationType.empty();
    }

    string describe() const override {
        return "Violation #" + to_string(id) + " | Plate: " + vehiclePlate +
            " | Type: " + violationType + " | Status: " + status;
    }

    virtual ~Violation() {}
};
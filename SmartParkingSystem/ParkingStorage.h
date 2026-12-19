#pragma once
#include "Storage.h"
#include "ParkingController.h"
#include <fstream>
#include <sstream>
using namespace std;

class ParkingStorage : public Storage {
private:
    ParkingController& controller;

public:
    ParkingStorage(ParkingController& c) : controller(c) {}

    // Each line: Space,id,zone,available(1/0)  or  Gate,id,location,open(1/0)
    bool save(const string& filename) const override {
        ofstream file(filename);
        if (!file.is_open()) return false;

        for (int i = 0; i < controller.getCount(); i++) {
            ParkingSpace* s = controller.getSpaceAt(i);
            file << "Space," << s->getId() << ","
                << s->getZone() << ","
                << s->isAvailable() << "\n";
        }
        for (int i = 0; i < controller.getGateCount(); i++) {
            Gate* g = controller.getGateAt(i);
            file << "Gate," << g->getId() << ","
                << g->getLocation() << ","
                << g->isOpen() << "\n";
        }
        return true;
    }

    bool load(const string& filename) override {
        ifstream file(filename);
        if (!file.is_open()) return false;

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string kind, idStr, text, flag;
            getline(ss, kind, ',');
            getline(ss, idStr, ',');
            getline(ss, text, ',');
            getline(ss, flag, ',');

            if (kind == "Space") {
                ParkingSpace* s = new ParkingSpace(stoi(idStr), text);
                s->setAvailable(flag == "1");
                if (controller.addSpace(s) == false) delete s;
            }
            else if (kind == "Gate") {
                Gate* g = new Gate(stoi(idStr), text);
                g->setOpen(flag == "1");
                if (controller.addGate(g) == false) delete g;
            }
        }
        return true;
    }
};

#pragma once
#include "Storage.h"
#include "Violation.h"
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

class ViolationStorage : public Storage {
private:
    vector<Violation*>& violations;

public:
    ViolationStorage(vector<Violation*>& list) : violations(list) {}

    bool save(const string& filename) const override {
        ofstream file(filename);
        if (!file.is_open()) return false;
        for (const Violation* v : violations) {
            file << v->getId() << ","
                << v->getVehiclePlate() << ","
                << v->getViolationType() << ","
                << v->getDetails() << ","
                << v->getStatus() << "\n";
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
            string idStr, plate, type, details, status;
            getline(ss, idStr, ',');
            getline(ss, plate, ',');
            getline(ss, type, ',');
            getline(ss, details, ',');
            getline(ss, status, ',');
            Violation* v = new Violation(stoi(idStr), plate, type, details);
            v->setStatus(status);
            violations.push_back(v);
        }
        return true;
    }
};
#pragma once
#include <string>
#include <map>
using namespace std;

class FineCalculator {
private:
    map<string, double> fineRates;

public:
    FineCalculator() {
        fineRates["No Permit"] = 50.0;
        fineRates["Expired Permit"] = 30.0;
        fineRates["Restricted Area"] = 75.0;
        fineRates["Double Parking"] = 40.0;
    }

    void setFineAmount(const string& violationType, double amount) {
        if (amount >= 0) {
            fineRates[violationType] = amount;
        }
    }

    double calculateFine(const string& violationType) const {
        auto it = fineRates.find(violationType);
        if (it != fineRates.end()) {
            return it->second;
        }
        return 0.0;
    }
};
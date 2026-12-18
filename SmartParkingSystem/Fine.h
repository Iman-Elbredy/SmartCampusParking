#pragma once
#include "Entity.h"
#include <string>
using namespace std;

class Fine : public Entity {
private:
    int violationId;
    string violationType;
    double amount;
    bool paid;

public:
    Fine(int id, int v, const string& type, double amt)
        : Entity(id), violationId(v), violationType(type), amount(amt), paid(false) {
    }

    int getViolationId() const {
        return violationId; 
    }
    string getViolationType() const { 
        return violationType; 
    }
    double getAmount() const { 
        return amount; 
    }
    bool isPaid() const { 
        return paid;
    }

    void setAmount(double amt) {
        if (amt >= 0) amount = amt;
    }

    void markPaid() { 
        paid = true; 
    }

    string describe() const override {
        return "Fine #" + to_string(id) + " | Violation #" + to_string(violationId) +
            " | Amount: $" + to_string(amount) + " | Paid: " + (paid ? "Yes" : "No");
    }

    virtual ~Fine() {}
};
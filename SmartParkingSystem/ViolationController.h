#pragma once
#include "BaseController.h"
#include "Violation.h"
#include "Fine.h"
#include "FineCalculator.h"
#include "Notification.h"
#include "ViolationView.h"
#include <vector>
using namespace std;

class ViolationController : public BaseController {
private:
    vector<Violation*> violations;
    vector<Fine*> fines;
    FineCalculator calculator;
    ConsoleNotifier notifier;
    ViolationView view;
    int nextFineId = 1;

public:
    bool recordViolation(Violation* v, const string& userEmail) {
        if (!v || !v->isValid()) {
            view.showMessage("Failed: missing vehicle plate or violation type.");
            return false;
        }
        violations.push_back(v);
        view.showMessage("Violation recorded for plate: " + v->getVehiclePlate());

        double amount = calculator.calculateFine(v->getViolationType());
        Fine* fine = new Fine(nextFineId++, v->getId(), v->getViolationType(), amount);
        fines.push_back(fine);

        notifier.send(userEmail, "Violation recorded (" + v->getViolationType() +
            "). Associated fine: $" + to_string(amount));
        return true;
    }

    void updateFineAmount(const string& violationType, double newAmount) {
        calculator.setFineAmount(violationType, newAmount);
        for (Fine* f : fines) {
            if (f->getViolationType() == violationType) {
                f->setAmount(newAmount);
            }
        }
        view.showMessage("Updated fine for '" + violationType + "' to $" + to_string(newAmount));
    }

    double getFineRate(const string& violationType) const {
        return calculator.calculateFine(violationType);
    }

    void showViolation(const Violation& v) const {
        view.displayViolation(v);
    }

    void showFine(const Fine& f) const {
        view.displayFine(f);
    }

    vector<Violation*>& getViolations() {
        return violations; 
    }
    int getCount() const override { 
        return static_cast<int>(violations.size());
    }
    int getFineCount() const { 
        return static_cast<int>(fines.size());
    }

    ~ViolationController() {
        for (Violation* v : violations) delete v;
        for (Fine* f : fines) delete f;
    }
};
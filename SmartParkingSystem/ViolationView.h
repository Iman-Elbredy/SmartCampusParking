#pragma once
#include "ConsoleView.h"
#include "Violation.h"
#include "Fine.h"
#include <iostream>
using namespace std;

class ViolationView : public ConsoleView {
public:
    void showMessage(const string& msg) const {
        show("[Violations] " + msg);
    }

    void displayViolation(const Violation& v) const {
        cout << "--- Violation Record ---" << endl;
        cout << v.describe() << endl;
        cout << "Details: " << v.getDetails() << endl;
        cout << "------------------------" << endl;
    }

    void displayFine(const Fine& f) const {
        cout << "--- Fine Record ---" << endl;
        cout << f.describe() << endl;
        cout << "-------------------" << endl;
    }
};
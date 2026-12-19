#pragma once
#include "ConsoleView.h"
#include "ParkingSpace.h"
#include "Gate.h"
#include <iostream>
using namespace std;

class ParkingView : public ConsoleView {
public:
    void showMessage(const string& msg) const {
        show("[Parking] " + msg);
    }

    void displaySpace(const ParkingSpace& s) const {
        cout << "--- Parking Space ---" << endl;
        cout << s.describe() << endl;
        cout << "---------------------" << endl;
    }

    void displayGate(const Gate& g) const {
        cout << "--- Gate ---" << endl;
        cout << g.describe() << endl;
        cout << "------------" << endl;
    }
};

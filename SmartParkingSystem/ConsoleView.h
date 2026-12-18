#pragma once
#ifndef CONSOLEVIEW_H
#define CONSOLEVIEW_H
#include <iostream>
#include <string>
using namespace std;

class ConsoleView {
public:
    

    void show(const string& message) const {
        cout << message << endl;
    }

    string ask(const string& prompt) const {
        cout << prompt;
        string input;
        getline(cin >> ws, input);
        return input;
    }

    virtual ~ConsoleView() {}
};

#endif
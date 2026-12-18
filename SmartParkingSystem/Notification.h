#pragma once
#include <string>
#include <iostream>
using namespace std;

class Notifier {
public:
    virtual void send(const string& recipient, const string& message) const = 0;
    virtual ~Notifier() {}
};

class ConsoleNotifier : public Notifier {
public:
    void send(const string& recipient, const string& message) const override {
        cout << "[Notification -> " << recipient << "] " << message << endl;
    }
};
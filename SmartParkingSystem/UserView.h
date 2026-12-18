#ifndef USERVIEW_H
#define USERVIEW_H

#include "ConsoleView.h"
#include "User.h"
#include <iostream>
#include <string>
using namespace std;

class UserView : public ConsoleView {
public:
    void displayUser(const User& user) const {
        show("--- User Profile ---");
        show("ID: " + to_string(user.getUserId()));
        show("Name: " + user.getName());
        show("Email: " + user.getEmail());
        user.displayRole();
        show("--------------------");
    }

    void showMessage(const string& msg) const {
        show("[System] " + msg);
    }
};

#endif
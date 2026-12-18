#ifndef USERCONTROLLER_H
#define USERCONTROLLER_H

#include "BaseController.h"
#include "User.h"
#include "UserView.h"
#include <vector>
using namespace std;

class UserController : public BaseController {
private:
    vector<User*> users;
    UserView view;

public:
   

    bool registerUser(User* user) {
        if (!user || !user->registerUser()) {
            view.showMessage("Registration failed: invalid user data.");
            return false;
        }
        for (User* u : users) {
            if (u->getEmail() == user->getEmail()) {
                view.showMessage("Registration failed: duplicate email.");
                return false;
            }
        }
        users.push_back(user);
        view.showMessage("User registered successfully: " + user->getName());
        return true;
    }

    User* login(const string& email, const string& password) {
        for (User* u : users) {
            if (u->getEmail() == email && u->checkPassword(password)) {
                view.showMessage("Login successful: " + u->getName());
                return u;
            }
        }
        view.showMessage("Login failed: wrong email or password.");
        return nullptr;
    }

    void showUserProfile(const User& user) const {
        view.displayUser(user);
    }

    int getUserCount() const {
        return users.size();
    }

    int getCount() const override {
        return users.size();
    }
    ~UserController() {
        for (User* u : users) {
            delete u;
        }
    }
};

#endif
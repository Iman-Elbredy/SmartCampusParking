#ifndef USER_H
#define USER_H

#include "Entity.h"
#include <string>
#include <iostream>
using namespace std;

class User : public Entity {
protected:
    int userId;
    string name;
    string email;
    string password;

public:
    User(int id, string n, string e, string p)
        : Entity(id), userId(id), name(n), email(e), password(p) {
    }

    
    int getUserId() const { return userId; }
    string getName() const { return name; }
    string getEmail() const { return email; }

    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    bool checkPassword(string p) const { return password == p; }

    string describe() const override {
        return "User #" + to_string(id) + ": " + name + " (" + email + ")";
    }

    virtual void displayRole() const = 0;

    virtual bool registerUser() {
        if (name.empty() || email.empty() || password.length() < 4) {
            return false;
        }
        return true;
    }
    virtual ~User() {}
};

#endif
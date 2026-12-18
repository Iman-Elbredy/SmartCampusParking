#ifndef FACULTY_H
#define FACULTY_H

#include "User.h"

class Faculty : public User {
private:
    string department;

public:
    Faculty(int id, string n, string e, string p, string dept)
        : User(id, n, e, p), department(dept) {
    }

    string getDepartment() const { return department; }

    void displayRole() const override {
        cout << "Role: Faculty (Dept: " << department << ")" << endl;
    }
};

#endif
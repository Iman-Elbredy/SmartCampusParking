#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    string studentIdNumber;

public:
    Student(int id, string n, string e, string p, string sid)
        : User(id, n, e, p), studentIdNumber(sid) {
    }

    string getStudentIdNumber() const { return studentIdNumber; }

    void displayRole() const override {
        cout << "Role: Student (ID: " << studentIdNumber << ")" << endl;
    }
};

#endif
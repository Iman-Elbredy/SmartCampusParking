#pragma once
#ifndef TESTUSERS_H
#define TESTUSERS_H
#include "UserController.h"
#include "Student.h"
#include "Faculty.h"
#include <cassert>
#include <iostream>
using namespace std;

void runUserTests() {
    UserController controller;

    Student* s1 = new Student(1, "std", "std@uni.edu", "pass123", "20250001");
    assert(controller.registerUser(s1) == true);
    assert(controller.getUserCount() == 1);

    Student* dup = new Student(2, "std Copy", "std@uni.edu", "pass123", "20250002");
    assert(controller.registerUser(dup) == false);
    delete dup;

    Faculty* invalid = new Faculty(3, "", "doaa@uni.edu", "12", "CS");
    assert(controller.registerUser(invalid) == false);
    delete invalid;

    assert(controller.login("std@uni.edu", "pass123") != nullptr);
    assert(controller.login("std@uni.edu", "wrong") == nullptr);

    cout << "[PASS] All User Management tests passed!" << endl;
}

#endif
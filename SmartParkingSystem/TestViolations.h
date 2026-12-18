#pragma once
#include "ViolationController.h"
#include "ViolationStorage.h"
#include <cassert>
#include <iostream>
using namespace std;

void runViolationTests() {
    ViolationController controller;

    Violation* v1 = new Violation(1, "ABC-123", "No Permit", "Parked in Zone A");
    assert(controller.recordViolation(v1, "std@uni.edu") == true);
    assert(controller.getCount() == 1);
    assert(controller.getFineCount() == 1);

    Violation* incomplete = new Violation(2, "", "No Permit", "Missing plate");
    assert(controller.recordViolation(incomplete, "std@uni.edu") == false);
    delete incomplete;
    assert(controller.getCount() == 1);

    controller.updateFineAmount("No Permit", 80.0);
    assert(controller.getFineRate("No Permit") == 80.0);

    ViolationStorage storage(controller.getViolations());
    assert(storage.save("violations_test.csv") == true);

    cout << "All Violation & Fine tests (AT11, AT12, AT13) passed" << endl;
}
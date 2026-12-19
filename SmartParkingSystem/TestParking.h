#pragma once
#include "ParkingController.h"
#include "ParkingStorage.h"
#include <cassert>
#include <iostream>
using namespace std;

void runParkingTests() {
    ParkingController controller;

    controller.addSpace(new ParkingSpace(1, "A"));
    controller.addSpace(new ParkingSpace(2, "A"));
    controller.addSpace(new ParkingSpace(3, "B"));
    controller.addGate(new Gate(1, "Main Entrance"));
    assert(controller.getCount() == 3);

    ParkingSpace* duplicate = new ParkingSpace(1, "C");
    assert(controller.addSpace(duplicate) == false);
    delete duplicate;

    ParkingSpace* noZone = new ParkingSpace(9, "");
    assert(controller.addSpace(noZone) == false);
    delete noZone;
    assert(controller.getCount() == 3);

    // AT9: availability shows Available and Occupied correctly
    assert(controller.getAvailableCount() == 3);
    assert(controller.occupySpace(3) == true);
    assert(controller.findSpace(3)->isAvailable() == false);
    assert(controller.findSpace(1)->isAvailable() == true);
    assert(controller.getAvailableCount() == 2);
    assert(controller.occupySpace(3) == false);
    assert(controller.freeSpace(3) == true);
    assert(controller.freeSpace(3) == false);
    assert(controller.getAvailableCount() == 3);

    // AT15: valid permit -> open signal
    assert(controller.processEntry(1, true) == true);
    assert(controller.findGate(1)->isOpen() == true);
    assert(controller.getAvailableCount() == 2);

    // AT16: invalid permit -> close signal
    assert(controller.processEntry(1, false) == false);
    assert(controller.findGate(1)->isOpen() == false);

    // Lot full -> close signal even with a valid permit
    assert(controller.allocateSpace() == true);
    assert(controller.allocateSpace() == true);
    assert(controller.allocateSpace() == false);
    assert(controller.processEntry(1, true) == false);
    assert(controller.findGate(1)->isOpen() == false);

    assert(controller.openGate(99) == false);

    // Storage: save then load into a new controller
    ParkingStorage storage(controller);
    assert(storage.save("parking_test.csv") == true);

    ParkingController loaded;
    ParkingStorage loader(loaded);
    assert(loader.load("parking_test.csv") == true);
    assert(loaded.getCount() == 3);
    assert(loaded.getGateCount() == 1);
    assert(loaded.findSpace(1)->isAvailable() == false);
    assert(loader.load("missing_file.csv") == false);

    cout << "All Parking & Gate tests (AT9, AT15, AT16) passed" << endl;
}

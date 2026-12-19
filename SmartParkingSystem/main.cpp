#include <iostream>
#include <memory>
#include <string>
#include "ConsoleView.h"
#include "Student.h"
#include "Faculty.h"
#include "UserController.h"
#include "Vehicle.h"
#include "Permit.h"
#include "PermitStorage.h"
#include "PermitController.h"
#include "PermitView.h"
#include "ParkingSpace.h"
#include "Gate.h"
#include "ParkingController.h"
#include "ParkingStorage.h"
#include "Violation.h"
#include "ViolationController.h"
#include "ViolationStorage.h"
#include "TestUsers.h"
#include "TestPermits.h"
#include "TestParking.h"
#include "TestViolations.h"

using namespace std;

int askInt(const ConsoleView& console, const string& prompt) {
    while (true) {
        try {
            return stoi(console.ask(prompt));
        }
        catch (...) {
            console.show("Please enter a valid number.");
        }
    }
}

double askDouble(const ConsoleView& console, const string& prompt) {
    while (true) {
        try {
            return stod(console.ask(prompt));
        }
        catch (...) {
            console.show("Please enter a valid amount.");
        }
    }
}

void runAllTests(const ConsoleView& console) {
    console.show("\n=== Running All Automated Tests ===");
    runUserTests();
    TestPermits::runTests();
    console.show("[PASS] All Vehicle & Permit tests (AT1-AT8, AT17) passed!");
    runParkingTests();
    runViolationTests();
    console.show("=== All Test Suites Passed ===\n");
}

int main() {
    ConsoleView console;

    UserController userController;
    VehicleStorage vehicleStorage;
    PermitStorage permitStorage;
    VehicleController vehicleController(vehicleStorage, vehicleStorage);
    PermitController permitController(vehicleStorage, permitStorage, permitStorage);
    PermitValidator permitValidator(permitStorage);
    PermitView permitView;
    ParkingController parkingController;
    ViolationController violationController;

    parkingController.addSpace(new ParkingSpace(1, "A"));
    parkingController.addSpace(new ParkingSpace(2, "A"));
    parkingController.addSpace(new ParkingSpace(3, "B"));
    parkingController.addGate(new Gate(1, "Main Entrance"));

    int nextUserId = 1;
    int nextPermitId = 1;
    int nextViolationId = 1;

    while (true) {
        console.show("\n===== Smart Campus Parking System =====");
        console.show("1.  Register User (Student / Faculty)");
        console.show("2.  Login & View Profile");
        console.show("3.  Register Vehicle");
        console.show("4.  Request & Issue Permit");
        console.show("5.  Validate Permit by Plate");
        console.show("6.  Revoke Permit");
        console.show("7.  Run Permit Expiration Check");
        console.show("8.  View Parking Availability");
        console.show("9.  Process Gate Entry (Permit + Gate)");
        console.show("10. Free Parking Space");
        console.show("11. Record Violation & Calculate Fine");
        console.show("12. Update Fine Rate");
        console.show("13. Save Parking & Violation Data");
        console.show("14. Load Parking & Violation Data");
        console.show("15. Run All Automated Tests");
        console.show("0.  Exit");

        int choice = askInt(console, "Choose an option: ");

        if (choice == 0) {
            console.show("Goodbye.");
            break;
        }
        else if (choice == 1) {
            string type = console.ask("Role (1 = Student, 2 = Faculty): ");
            string name = console.ask("Name: ");
            string email = console.ask("Email: ");
            string password = console.ask("Password (min 4 chars): ");

            User* newUser = nullptr;
            if (type == "1") {
                string studentId = console.ask("Student ID: ");
                newUser = new Student(nextUserId, name, email, password, studentId);
            }
            else if (type == "2") {
                string dept = console.ask("Department: ");
                newUser = new Faculty(nextUserId, name, email, password, dept);
            }
            else {
                console.show("Invalid role selection.");
                continue;
            }

            if (userController.registerUser(newUser)) {
                console.show("Assigned User ID: " + to_string(nextUserId));
                nextUserId++;
            }
            else {
                delete newUser;
            }
        }
        else if (choice == 2) {
            string email = console.ask("Email: ");
            string password = console.ask("Password: ");
            User* loggedIn = userController.login(email, password);
            if (loggedIn) {
                userController.showUserProfile(*loggedIn);
            }
        }
        else if (choice == 3) {
            int ownerId = askInt(console, "Owner User ID: ");
            string plate = console.ask("Plate Number: ");
            string model = console.ask("Vehicle Model: ");
            string color = console.ask("Vehicle Color: ");

            Vehicle v(plate, model, color, ownerId);
            string msg;
            vehicleController.registerVehicle(v, msg);
            permitView.displayMessage(msg);
        }
        else if (choice == 4) {
            int userId = askInt(console, "Owner User ID: ");
            string plate = console.ask("Vehicle Plate Number: ");
            string msg;

            if (!permitController.requestPermit(nextPermitId, plate, userId, msg)) {
                permitView.displayMessage(msg);
                continue;
            }
            permitView.displayMessage(msg);

            int issueDay = askInt(console, "Issue Day: ");
            int issueMonth = askInt(console, "Issue Month: ");
            int issueYear = askInt(console, "Issue Year: ");
            int expDay = askInt(console, "Expiry Day: ");
            int expMonth = askInt(console, "Expiry Month: ");
            int expYear = askInt(console, "Expiry Year: ");

            Date issueDate = { issueDay, issueMonth, issueYear };
            Date expiryDate = { expDay, expMonth, expYear };

            if (permitController.createPermit(nextPermitId, issueDate, expiryDate, msg)) {
                permitView.displayMessage(msg);
                shared_ptr<Permit> p = permitStorage.findPermit(nextPermitId);
                if (p) {
                    p->updateStatus();
                    permitView.displayPermit(*p);
                }
            }
            else {
                permitView.displayMessage(msg);
            }
            nextPermitId++;
        }
        else if (choice == 5) {
            string plate = console.ask("Vehicle Plate Number: ");
            string reason;
            bool valid = permitValidator.validatePermit(plate, reason);
            permitView.displayMessage(string(valid ? "VALID: " : "INVALID: ") + reason);
        }
        else if (choice == 6) {
            int permitId = askInt(console, "Permit ID to revoke: ");
            bool revoked = permitController.revokePermit(permitId);
            permitView.displayMessage(revoked ? "Permit revoked." : "Failed to revoke permit.");
        }
        else if (choice == 7) {
            int expired = permitValidator.expirePermits();
            permitView.displayMessage("Permits newly expired: " + to_string(expired));
        }
        else if (choice == 8) {
            parkingController.showAvailability();
        }
        else if (choice == 9) {
            int gateId = askInt(console, "Gate ID (default 1): ");
            string plate = console.ask("Vehicle Plate Number: ");
            string reason;
            bool valid = permitValidator.validatePermit(plate, reason);
            permitView.displayMessage("Permit check: " + reason);

            bool entered = parkingController.processEntry(gateId, valid);
            console.show(entered ? "Entry granted." : "Entry denied.");
        }
        else if (choice == 10) {
            int spaceId = askInt(console, "Space ID to free: ");
            if (parkingController.freeSpace(spaceId)) {
                console.show("Space #" + to_string(spaceId) + " is now available.");
            }
        }
        else if (choice == 11) {
            string plate = console.ask("Vehicle Plate Number: ");
            string type = console.ask("Violation Type (No Permit / Expired Permit / Restricted Area / Double Parking): ");
            string details = console.ask("Details: ");
            string email = console.ask("User Email for Notification: ");

            Violation* v = new Violation(nextViolationId, plate, type, details);
            if (violationController.recordViolation(v, email)) {
                violationController.showViolation(*v);
                nextViolationId++;
            }
            else {
                delete v;
            }
        }
        else if (choice == 12) {
            string type = console.ask("Violation Type: ");
            double amount = askDouble(console, "New Fine Amount: ");
            violationController.updateFineAmount(type, amount);
        }
        else if (choice == 13) {
            ParkingStorage parkingStorage(parkingController);
            ViolationStorage violationStorage(violationController.getViolations());
            bool pSaved = parkingStorage.save("parking_data.csv");
            bool vSaved = violationStorage.save("violations_data.csv");
            console.show(string("Parking saved: ") + (pSaved ? "Yes" : "No"));
            console.show(string("Violations saved: ") + (vSaved ? "Yes" : "No"));
        }
        else if (choice == 14) {
            ParkingStorage parkingStorage(parkingController);
            ViolationStorage violationStorage(violationController.getViolations());
            bool pLoaded = parkingStorage.load("parking_data.csv");
            bool vLoaded = violationStorage.load("violations_data.csv");
            console.show(string("Parking loaded: ") + (pLoaded ? "Yes" : "No"));
            console.show(string("Violations loaded: ") + (vLoaded ? "Yes" : "No"));
        }
        else if (choice == 15) {
            runAllTests(console);
        }
        else {
            console.show("Unknown option.");
        }
    }

    return 0;
}

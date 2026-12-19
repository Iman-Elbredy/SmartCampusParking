#ifndef TESTPERMITS_H
#define TESTPERMITS_H

#include <cassert>
#include <memory>
#include "Vehicle.h"
#include "Permit.h"
#include "PermitStorage.h"
#include "PermitController.h"

using namespace std;

// a permit subclass used to test that subclasses can replace Permit
// (valid only on its issue date, like a temporary pass)
class TemporaryPermitForTest : public Permit
{
public:

    using Permit::isValid;

    TemporaryPermitForTest(int permitId, Date issueDate, Date expiryDate, PermitStatus status)
        : Permit(permitId, issueDate, expiryDate, status)
    {
    }

    bool isValid(Date today)
    {
        Date start = getIssueDate();

        return Permit::isValid(today) && !today.isBefore(start) && !start.isBefore(today);
    }
};

class TestPermits
{
public:

    // AT1 + AT2 (FR1)
    static void testRegisterVehicle()
    {
        VehicleStorage vehicleStorage;
        VehicleController vehicleController(vehicleStorage, vehicleStorage);
        string message;

        Vehicle vehicle("ABC123", "Toyota", "Red", 1);
        assert(vehicleController.registerVehicle(vehicle, message));

        Vehicle missingPlate("", "Toyota", "Red", 1);
        assert(!vehicleController.registerVehicle(missingPlate, message));

        Vehicle duplicate("ABC123", "Toyota", "Red", 1);
        assert(!vehicleController.registerVehicle(duplicate, message));
    }

    // AT3 (FR2)
    static void testVehicleLinkedToUser()
    {
        VehicleStorage vehicleStorage;
        VehicleController vehicleController(vehicleStorage, vehicleStorage);
        string message;

        Vehicle vehicle("ABC123", "Toyota", "Red", 5);
        vehicleController.registerVehicle(vehicle, message);

        Vehicle found("", "", "", 0);
        assert(vehicleStorage.findVehicle("ABC123", found));
        assert(found.getOwnerId() == 5);
        assert(vehicleStorage.countVehiclesByOwner(5) == 1);
    }

    // AT4 + AT5 (FR3)
    static void testRequestPermit()
    {
        VehicleStorage vehicleStorage;
        PermitStorage permitStorage;
        VehicleController vehicleController(vehicleStorage, vehicleStorage);
        PermitController permitController(vehicleStorage, permitStorage, permitStorage);
        string message;

        assert(!permitController.requestPermit(1, "ABC123", 1, message));

        Vehicle vehicle("ABC123", "Toyota", "Red", 1);
        vehicleController.registerVehicle(vehicle, message);

        assert(permitController.requestPermit(1, "ABC123", 1, message));

        shared_ptr<Permit> found = permitStorage.findPermit(1);
        assert(found != nullptr);
        assert(found->getStatus() == Requested);
    }

    // AT6 (FR4)
    static void testIssuePermit()
    {
        VehicleStorage vehicleStorage;
        PermitStorage permitStorage;
        VehicleController vehicleController(vehicleStorage, vehicleStorage);
        PermitController permitController(vehicleStorage, permitStorage, permitStorage);
        string message;

        Vehicle vehicle("ABC123", "Toyota", "Red", 1);
        vehicleController.registerVehicle(vehicle, message);
        permitController.requestPermit(10, "ABC123", 1, message);

        assert(permitController.createPermit(10, { 1, 1, 2026 }, { 31, 12, 2099 }, message));

        shared_ptr<Permit> found = permitStorage.findPermit(10);
        assert(found->getStatus() == Issued);
        assert(found->getExpiryDate().year == 2099);
    }

    // AT7 + AT8 (FR5)
    static void testVerifyPermit()
    {
        VehicleStorage vehicleStorage;
        PermitStorage permitStorage;
        VehicleController vehicleController(vehicleStorage, vehicleStorage);
        PermitController permitController(vehicleStorage, permitStorage, permitStorage);
        PermitValidator validator(permitStorage);
        string message;
        string reason;

        Vehicle vehicle("ABC123", "Toyota", "Red", 1);
        vehicleController.registerVehicle(vehicle, message);
        permitController.requestPermit(10, "ABC123", 1, message);
        permitController.createPermit(10, { 1, 1, 2026 }, { 31, 12, 2099 }, message);

        assert(validator.validatePermit("ABC123", reason));

        shared_ptr<Permit> active = validator.getActivePermit("ABC123");
        assert(active != nullptr);
        assert(active->getPermitId() == 10);

        permitController.revokePermit(10);
        assert(!validator.validatePermit("ABC123", reason));
        assert(reason == "Permit is revoked");

        assert(!validator.validatePermit("XYZ999", reason));
        assert(reason == "No permit found");
    }

    // AT17 (FR12)
    static void testExpirePermit()
    {
        VehicleStorage vehicleStorage;
        PermitStorage permitStorage;
        VehicleController vehicleController(vehicleStorage, vehicleStorage);
        PermitController permitController(vehicleStorage, permitStorage, permitStorage);
        PermitValidator validator(permitStorage);
        string message;
        string reason;

        Vehicle vehicle("ABC123", "Toyota", "Red", 1);
        vehicleController.registerVehicle(vehicle, message);
        permitController.requestPermit(20, "ABC123", 1, message);
        permitController.createPermit(20, { 1, 1, 1999 }, { 1, 1, 2000 }, message);

        assert(validator.expirePermits() == 1);

        shared_ptr<Permit> found = permitStorage.findPermit(20);
        assert(found->getStatus() == Expired);

        assert(!validator.validatePermit("ABC123", reason));
        assert(reason == "Permit is expired");

        found->setExpiryDate({ 31, 12, 2099 });
        found->renew();
        assert(found->getStatus() == Issued);
    }

    // AT17 with fixed dates (does not depend on today's date)
    static void testValidityWithGivenDate()
    {
        Permit permit(1, { 1, 1, 2026 }, { 31, 12, 2026 }, Issued);

        assert(permit.isValid({ 15, 6, 2026 }));
        assert(!permit.isValid({ 1, 1, 2027 }));
        assert(!permit.isValid({ 1, 1, 2025 }));

        permit.updateStatus({ 1, 1, 2027 });
        assert(permit.getStatus() == Expired);
    }

    // a Permit subclass can be stored and validated like any Permit
    static void testPermitSubclassCanReplacePermit()
    {
        PermitStorage permitStorage;
        PermitValidator validator(permitStorage);
        string reason;

        permitStorage.savePermit("TMP111",
            make_shared<TemporaryPermitForTest>(5, Date{ 1, 1, 2026 }, Date{ 31, 12, 2099 }, Issued));

        assert(validator.validatePermit("TMP111", reason, { 1, 1, 2026 }));
        assert(!validator.validatePermit("TMP111", reason, { 2, 1, 2026 }));
    }

    static void runTests()
    {
        testRegisterVehicle();
        testVehicleLinkedToUser();
        testRequestPermit();
        testIssuePermit();
        testVerifyPermit();
        testExpirePermit();
        testValidityWithGivenDate();
        testPermitSubclassCanReplacePermit();
    }
};

#endif

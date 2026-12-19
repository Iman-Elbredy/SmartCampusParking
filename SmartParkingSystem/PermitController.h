#ifndef PERMITCONTROLLER_H
#define PERMITCONTROLLER_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include "Vehicle.h"
#include "Permit.h"
#include "PermitStorage.h"

using namespace std;

// FR1, FR2: vehicle registration
class VehicleController
{
private:
    IVehicleReader& vehicleReader;
    IVehicleWriter& vehicleWriter;

public:

    VehicleController(IVehicleReader& vehicleReader, IVehicleWriter& vehicleWriter)
        : vehicleReader(vehicleReader), vehicleWriter(vehicleWriter)
    {
    }

    bool registerVehicle(Vehicle& vehicle, string& message)
    {
        if (!vehicle.registerVehicle())
        {
            message = "Vehicle information is missing or invalid";
            return false;
        }

        Vehicle existing("", "", "", 0);

        if (vehicleReader.findVehicle(vehicle.getPlateNumber(), existing))
        {
            message = "Vehicle is already registered";
            return false;
        }

        vehicleWriter.saveVehicle(vehicle);
        message = "Vehicle registered successfully";
        return true;
    }
};

// FR3, FR4: permit request and creation
class PermitController
{
private:
    IVehicleReader& vehicleReader;
    IPermitReader& permitReader;
    IPermitWriter& permitWriter;

public:

    PermitController(IVehicleReader& vehicleReader, IPermitReader& permitReader,
        IPermitWriter& permitWriter)
        : vehicleReader(vehicleReader), permitReader(permitReader),
        permitWriter(permitWriter)
    {
    }

    bool requestPermit(int permitId, string plateNumber, int userId, string& message)
    {
        Vehicle vehicle("", "", "", 0);

        if (!vehicleReader.findVehicle(plateNumber, vehicle) ||
            vehicle.getOwnerId() != userId)
        {
            message = "Please register a vehicle first";
            return false;
        }

        Date empty = { 0, 0, 0 };

        permitWriter.savePermit(plateNumber,
            make_shared<Permit>(permitId, empty, empty, Requested));

        message = "Permit request submitted";
        return true;
    }

    bool createPermit(int permitId, Date issueDate, Date expiryDate, string& message)
    {
        shared_ptr<Permit> permit = permitReader.findPermit(permitId);

        if (!permit)
        {
            message = "Permit request not found";
            return false;
        }

        if (permit->getStatus() != Requested)
        {
            message = "Permit cannot be issued";
            return false;
        }

        if (expiryDate.isBefore(issueDate))
        {
            message = "Invalid validity period";
            return false;
        }

        permit->setIssueDate(issueDate);
        permit->setExpiryDate(expiryDate);
        permit->issue();

        message = "Permit issued successfully";
        return true;
    }

    bool rejectPermit(int permitId)
    {
        shared_ptr<Permit> permit = permitReader.findPermit(permitId);

        if (!permit)
            return false;

        permit->reject();
        return permit->getStatus() == Rejected;
    }

    bool revokePermit(int permitId)
    {
        shared_ptr<Permit> permit = permitReader.findPermit(permitId);

        if (!permit)
            return false;

        permit->revoke();
        return permit->getStatus() == Revoked;
    }
};

// FR5, FR12: permit validation and expiration
class PermitValidator
{
private:
    IPermitReader& permitReader;
    map<PermitStatus, string> invalidReasons;

public:

    PermitValidator(IPermitReader& permitReader) : permitReader(permitReader)
    {
        invalidReasons[Expired] = "Permit is expired";
        invalidReasons[Revoked] = "Permit is revoked";
        invalidReasons[Issued] = "Permit validity has not started yet";
    }

    bool validatePermit(Permit& permit, Date today = Date::today())
    {
        permit.updateStatus(today);
        return permit.isValid(today);
    }

    bool validatePermit(string plateNumber, string& reason, Date today = Date::today())
    {
        shared_ptr<Permit> permit = permitReader.findLatestPermit(plateNumber);

        if (!permit)
        {
            reason = "No permit found";
            return false;
        }

        permit->updateStatus(today);

        if (permit->isValid(today))
        {
            reason = "Permit is active";
            return true;
        }

        if (invalidReasons.count(permit->getStatus()) > 0)
            reason = invalidReasons[permit->getStatus()];
        else
            reason = "Permit is invalid";

        return false;
    }

    shared_ptr<Permit> getActivePermit(string plateNumber, Date today = Date::today())
    {
        vector<shared_ptr<Permit>> found = permitReader.findPermitsByPlate(plateNumber);

        for (int i = 0; i < found.size(); i++)
        {
            found[i]->updateStatus(today);

            if (found[i]->isValid(today))
                return found[i];
        }

        return nullptr;
    }

    int expirePermits(Date today = Date::today())
    {
        int count = 0;
        vector<shared_ptr<Permit>> all = permitReader.getAllPermits();

        for (int i = 0; i < all.size(); i++)
        {
            PermitStatus before = all[i]->getStatus();

            all[i]->updateStatus(today);

            if (before != Expired && all[i]->getStatus() == Expired)
                count++;
        }

        return count;
    }
};

#endif

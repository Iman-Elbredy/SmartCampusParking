#ifndef PERMITSTORAGE_H
#define PERMITSTORAGE_H

#include <vector>
#include <string>
#include <utility>
#include <memory>
#include "Permit.h"
#include "Vehicle.h"

using namespace std;

// ---------- Vehicle storage interfaces ----------

class IVehicleReader
{
public:

    virtual ~IVehicleReader()
    {
    }

    virtual bool findVehicle(string plateNumber, Vehicle& vehicle) = 0;

    virtual int countVehiclesByOwner(int ownerId) = 0;
};

class IVehicleWriter
{
public:

    virtual ~IVehicleWriter()
    {
    }

    virtual void saveVehicle(Vehicle vehicle) = 0;

    virtual void clear() = 0;
};

// ---------- Permit storage interfaces ----------

class IPermitReader
{
public:

    virtual ~IPermitReader()
    {
    }

    virtual shared_ptr<Permit> findPermit(int permitId) = 0;

    virtual shared_ptr<Permit> findLatestPermit(string plateNumber) = 0;

    virtual vector<shared_ptr<Permit>> findPermitsByPlate(string plateNumber) = 0;

    virtual vector<shared_ptr<Permit>> getAllPermits() = 0;
};

class IPermitWriter
{
public:

    virtual ~IPermitWriter()
    {
    }

    virtual void savePermit(string plateNumber, shared_ptr<Permit> permit) = 0;

    virtual void clear() = 0;
};

// ---------- Implementations (in memory) ----------

class VehicleStorage : public IVehicleReader, public IVehicleWriter
{
private:
    vector<Vehicle> vehicles;

public:

    void saveVehicle(Vehicle vehicle)
    {
        vehicles.push_back(vehicle);
    }

    bool findVehicle(string plateNumber, Vehicle& vehicle)
    {
        for (int i = 0; i < vehicles.size(); i++)
        {
            if (vehicles[i].getPlateNumber() == plateNumber)
            {
                vehicle = vehicles[i];
                return true;
            }
        }

        return false;
    }

    int countVehiclesByOwner(int ownerId)
    {
        int count = 0;

        for (int i = 0; i < vehicles.size(); i++)
        {
            if (vehicles[i].getOwnerId() == ownerId)
                count++;
        }

        return count;
    }

    void clear()
    {
        vehicles.clear();
    }
};

class PermitStorage : public IPermitReader, public IPermitWriter
{
private:
    vector<pair<string, shared_ptr<Permit>>> permits;

public:

    void savePermit(string plateNumber, shared_ptr<Permit> permit)
    {
        permits.push_back({ plateNumber, permit });
    }

    shared_ptr<Permit> findPermit(int permitId)
    {
        for (int i = 0; i < permits.size(); i++)
        {
            if (permits[i].second->getPermitId() == permitId)
                return permits[i].second;
        }

        return nullptr;
    }

    shared_ptr<Permit> findLatestPermit(string plateNumber)
    {
        for (int i = permits.size() - 1; i >= 0; i--)
        {
            if (permits[i].first == plateNumber)
                return permits[i].second;
        }

        return nullptr;
    }

    vector<shared_ptr<Permit>> findPermitsByPlate(string plateNumber)
    {
        vector<shared_ptr<Permit>> result;

        for (int i = 0; i < permits.size(); i++)
        {
            if (permits[i].first == plateNumber)
                result.push_back(permits[i].second);
        }

        return result;
    }

    vector<shared_ptr<Permit>> getAllPermits()
    {
        vector<shared_ptr<Permit>> result;

        for (int i = 0; i < permits.size(); i++)
            result.push_back(permits[i].second);

        return result;
    }

    void clear()
    {
        permits.clear();
    }
};

#endif

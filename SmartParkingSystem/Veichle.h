#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

class Vehicle
{
private:
    string plateNumber;
    string model;
    string color;
    int ownerId;

public:

    Vehicle(string plateNumber, string model, string color, int ownerId)
    {
        this->plateNumber = plateNumber;
        this->model = model;
        this->color = color;
        this->ownerId = ownerId;
    }

    bool registerVehicle()
    {
        return !plateNumber.empty() && !model.empty() && !color.empty();
    }

    string getPlateNumber()
    {
        return plateNumber;
    }

    void setPlateNumber(string plateNumber)
    {
        this->plateNumber = plateNumber;
    }

    string getModel()
    {
        return model;
    }

    void setModel(string model)
    {
        this->model = model;
    }

    string getColor()
    {
        return color;
    }

    void setColor(string color)
    {
        this->color = color;
    }

    int getOwnerId()
    {
        return ownerId;
    }

    void setOwnerId(int ownerId)
    {
        this->ownerId = ownerId;
    }
};

#endif

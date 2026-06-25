#ifndef VEHICLEFLEET_H
#define VEHICLEFLEET_H

#include "Vehicle.h"
#include "Strategy.h"
#include <vector>
#include <functional>

class VehicleFleet {
private:
    class Impl;
    Impl* impl;

public:
    VehicleFleet();
    ~VehicleFleet();

    VehicleFleet(const VehicleFleet& other);
    VehicleFleet& operator=(const VehicleFleet& other);

    void addVehicle(Vehicle* vehicle);

    void removeVehicle(int index);

    Vehicle* getVehicle(int index) const;

    Vehicle* recommendVehicle() const;

    void setStrategy(RecommendationStrategy* strategy);

    double calculateTotalCost() const;

    std::vector<Vehicle*> filterVehicles(
        std::function<bool(Vehicle*)> callback) const;

    class Iterator {
    private:
        std::vector<Vehicle*>::iterator it;

    public:
        Iterator(std::vector<Vehicle*>::iterator it);

        Vehicle*& operator*();

        Iterator& operator++();

        bool operator!=(const Iterator& other) const;
    };

    Iterator begin();
    Iterator end();
};

#endif
#include "VehicleFleet.h"
#include <iostream>
#include <algorithm>

bool availableOnly(Vehicle* v) {
    return v->isAvailable();
}

int main() {

    VehicleFleet fleet;

    fleet.addVehicle(
        new Car("C1", "John", true, 5, 100));

    fleet.addVehicle(
        new Motorcycle("M1", "Mike", false, 3, 20));

    // strategy
    fleet.setStrategy(new CheapestStrategy());

    Vehicle* recommended =
        fleet.recommendVehicle();

    // callback
    auto filtered = fleet.filterVehicles(availableOnly);

    // deep copy
    VehicleFleet copiedFleet = fleet;

    // iterator
    int variant = 1;
    std::for_each(fleet.begin(), fleet.end(), [&variant](Vehicle* curr) {

        // polymorphism
        std::string status = curr->isAvailable() ? "available" : "unavailable";
        std::cout << variant << " Variant\n";
        std::cout << "Vehicle: " << curr->getId() << "\n";
        std::cout << "Driver: " << curr->getDriver() << "\n";
        std::cout << "Cost: " << curr->calculateRentalCost() << "\n";
        std::cout << "Status: " << status << "\n\n";
        variant++;

    });

    std::cout << "Number of available vehicles: " << filtered.size() << "\n";
    std::cout << "Recommended: " << recommended->getId() << "\n";

    return 0;
}
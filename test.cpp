#include "VehicleFleet.h"
#include "Strategy.h"
#include <cassert>
#include <iostream>
#include <algorithm>

int main() {

    // Polymorphism
    VehicleFleet fleet;
    fleet.addVehicle(new Car("C1", "John", true, 5, 100));
    fleet.addVehicle(new Motorcycle("M1", "Mike", true, 3, 20));
    
    assert(fleet.calculateTotalCost() == 430); 
    std::cout << "Polymorphic cost calculation done\n";

    // Deep copy (prototype)
    VehicleFleet copied = fleet;
    assert(copied.calculateTotalCost() == fleet.calculateTotalCost());
    copied.removeVehicle(0);
    assert(fleet.getVehicle(0)->getId() == "C1");
    std::cout << "Deep copy done\n";

    // Strategy
    fleet.setStrategy(new CheapestStrategy());
    assert(fleet.recommendVehicle()->getId() == "M1");
    std::cout << "Strategy pattern done\n";

    // Callback
    auto available = fleet.filterVehicles([](Vehicle* v) { return v->isAvailable(); });
    assert(available.size() == 2);
    std::cout << "Callback filter done\n";

    // Iterator
    int count = 0;
    std::for_each(fleet.begin(), fleet.end(), [&count](Vehicle*) { ++count; });
    assert(count == 2);
    std::cout << "Custom iterator done\n";

    /* 6. TRUCK (test)
    Truck* t = new Truck("T1", "Bob", true, 5, 1000.0, 50.0);
    assert(t->calculateRentalCost() == 1050.0); // 5*100 + 1000*0.5 + 50
    t->loadCargo(); // Child-specific method
    Vehicle* v = t; 
    v->displayInfo(); // Polymorphic call
    delete t;
    */

    std::cout << "All tests passed.\n";
    return 0;
}
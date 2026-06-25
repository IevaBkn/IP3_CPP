#include "VehicleFleet.h"

class VehicleFleet::Impl {
public:
    std::vector<Vehicle*> vehicles;
    RecommendationStrategy* strategy = nullptr;
};

VehicleFleet::VehicleFleet() {
    impl = new Impl();
}

VehicleFleet::~VehicleFleet() {
    for (auto v : impl->vehicles)
        delete v;

    delete impl;
}

VehicleFleet::VehicleFleet(const VehicleFleet& other) {
    impl = new Impl();

    for (auto v : other.impl->vehicles) {
        impl->vehicles.push_back(v->clone());
    }

    impl->strategy = other.impl->strategy;
}

VehicleFleet& VehicleFleet::operator=(
    const VehicleFleet& other) {

    if (this == &other)
        return *this;

    for (auto v : impl->vehicles)
        delete v;

    impl->vehicles.clear();

    for (auto v : other.impl->vehicles) {
        impl->vehicles.push_back(v->clone());
    }

    impl->strategy = other.impl->strategy;

    return *this;
}

void VehicleFleet::addVehicle(Vehicle* vehicle) {
    impl->vehicles.push_back(vehicle);
}

void VehicleFleet::removeVehicle(int index) {
    delete impl->vehicles[index];
    impl->vehicles.erase(
        impl->vehicles.begin() + index);
}

Vehicle* VehicleFleet::getVehicle(int index) const {
    return impl->vehicles[index];
}

void VehicleFleet::setStrategy(
    RecommendationStrategy* strategy) {

    impl->strategy = strategy;
}

Vehicle* VehicleFleet::recommendVehicle() const {
    if (!impl->strategy)
        throw StrategyNotSetException();

    return impl->strategy->recommend(
        impl->vehicles);
}

double VehicleFleet::calculateTotalCost() const {
    double total = 0;

    for (auto v : impl->vehicles) {
        total += v->calculateRentalCost();
    }

    return total;
}

std::vector<Vehicle*> VehicleFleet::filterVehicles(
    std::function<bool(Vehicle*)> callback) const {

    std::vector<Vehicle*> result;

    for (auto v : impl->vehicles) {
        if (callback(v))
            result.push_back(v);
    }

    return result;
}

VehicleFleet::Iterator::Iterator(
    std::vector<Vehicle*>::iterator it)
    : it(it) {}

Vehicle*& VehicleFleet::Iterator::operator*() {
    return *it;
}

VehicleFleet::Iterator&
VehicleFleet::Iterator::operator++() {
    ++it;
    return *this;
}

bool VehicleFleet::Iterator::operator!=(
    const Iterator& other) const {

    return it != other.it;
}

VehicleFleet::Iterator VehicleFleet::begin() {
    return Iterator(impl->vehicles.begin());
}

VehicleFleet::Iterator VehicleFleet::end() {
    return Iterator(impl->vehicles.end());
}
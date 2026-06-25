#include "Strategy.h"

const char* StrategyNotSetException::what() const noexcept {
    return "Strategy not set.";
}

Vehicle* CheapestStrategy::recommend(
    const std::vector<Vehicle*>& vehicles) const {

    if (vehicles.empty())
        return nullptr;

    Vehicle* bestAvailable = nullptr;
    Vehicle* bestOverall   = nullptr;

    for (auto v : vehicles) {
        double cost = v->calculateRentalCost();
        if (!bestOverall || cost < bestOverall->calculateRentalCost()) {
            bestOverall = v;
        }
        if (v->isAvailable() && 
            (!bestAvailable || cost < bestAvailable->calculateRentalCost())) {
            bestAvailable = v;
        }

    }
    return bestAvailable ? bestAvailable : bestOverall;
}

Vehicle* AvailableStrategy::recommend(const std::vector<Vehicle*>& vehicles) const {

    for (auto v : vehicles) {
        if (v->isAvailable())
            return v;
    }

    return nullptr;
}
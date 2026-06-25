#ifndef STRATEGY_H
#define STRATEGY_H

#include "Vehicle.h"
#include <vector>
#include <stdexcept>

class StrategyNotSetException : public std::exception {
public:
    const char* what() const noexcept override;
};

class RecommendationStrategy {
public:
    virtual ~RecommendationStrategy() {}
    virtual Vehicle* recommend(
        const std::vector<Vehicle*>& vehicles) const = 0;
};

class CheapestStrategy : public RecommendationStrategy {
public:
    Vehicle* recommend(
        const std::vector<Vehicle*>& vehicles) const override;
};

class AvailableStrategy : public RecommendationStrategy {
public:
    Vehicle* recommend(
        const std::vector<Vehicle*>& vehicles) const override;
};

#endif
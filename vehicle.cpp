#include "Vehicle.h"
#include <iostream>

const char* NotImplementedException::what() const noexcept {
    return "Method not implemented.";
}

// Vehicle (base)
Vehicle::Vehicle(std::string id, std::string driver,
                 bool available, int rentalDays)
    : id(id), driver(driver),
      available(available), rentalDays(rentalDays) {}

Vehicle::~Vehicle() {}

double Vehicle::calculateRentalCost() const {
    if (rentalDays < 0) return 0.0;
    
    return (rentalDays * getBaseDailyRate()) + getAdditionalFees();
}

bool Vehicle::isAvailable() const { return available; }
std::string Vehicle::getId() const { return id; }
std::string Vehicle::getDriver() const { return driver; }
bool Vehicle::operator<(const Vehicle& other) const { return id < other.id; }

// Car
Car::Car(std::string id, std::string driver, bool available, 
         int rentalDays, double insuranceFee)
    : Vehicle(id, driver, available, rentalDays), insuranceFee(insuranceFee) {}


Car::Car(const Car& other) 
    : Vehicle(other.id, other.driver, other.available, other.rentalDays), 
      insuranceFee(other.insuranceFee) {}

Car& Car::operator=(const Car& other) {
    if (this != &other) {
        this->id = other.id;
        this->driver = other.driver;
        this->available = other.available;
        this->rentalDays = other.rentalDays;
        this->insuranceFee = other.insuranceFee;
    }
    return *this;
}

double Car::getBaseDailyRate() const { return 50.0; } 
double Car::getAdditionalFees() const { return insuranceFee; }

void Car::displayInfo() const {
    std::cout << "Car: " << id << " Driver: " << driver 
              << " Cost: " << calculateRentalCost() << std::endl;
}

void Car::enableGPS() {
    std::cout << "GPS enabled for car " << id << std::endl;
}

Vehicle* Car::clone() const { return new Car(*this); }

// Motorcycle
Motorcycle::Motorcycle(std::string id, std::string driver, bool available, 
                       int rentalDays, double helmetFee)
    : Vehicle(id, driver, available, rentalDays), helmetFee(helmetFee) {}

    
Motorcycle::Motorcycle(const Motorcycle& other)
    : Vehicle(other.id, other.driver, other.available, other.rentalDays), 
      helmetFee(other.helmetFee) {}

Motorcycle& Motorcycle::operator=(const Motorcycle& other) {
    if (this != &other) {
        this->id = other.id;
        this->driver = other.driver;
        this->available = other.available;
        this->rentalDays = other.rentalDays;
        this->helmetFee = other.helmetFee;
    }
    return *this;
}

double Motorcycle::getBaseDailyRate() const { return 20.0; }
double Motorcycle::getAdditionalFees() const { return helmetFee; }

void Motorcycle::displayInfo() const {
    std::cout << "Motorcycle: " << id << " Driver: " << driver 
              << " Cost: " << calculateRentalCost() << std::endl;
}

void Motorcycle::provideHelmet() {
    std::cout << "Helmet provided for motorcycle " << id << std::endl;
}

Vehicle* Motorcycle::clone() const { return new Motorcycle(*this); }
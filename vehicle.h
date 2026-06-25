#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <stdexcept>

class NotImplementedException : public std::exception {
public:
    const char* what() const noexcept override;
};

class Vehicle {
protected:
    std::string id;
    std::string driver;
    bool available;
    int rentalDays;

    virtual double getBaseDailyRate() const = 0;
    
    // Additional costs
    virtual double getAdditionalFees() const = 0;

public:
    Vehicle(std::string id, std::string driver, bool available, int rentalDays);
    virtual ~Vehicle();

    Vehicle(const Vehicle& other) = delete;
    Vehicle& operator=(const Vehicle& other) = delete;

    virtual double calculateRentalCost() const;

    virtual void displayInfo() const = 0;
    virtual Vehicle* clone() const = 0;

    bool isAvailable() const;
    std::string getId() const;
    std::string getDriver() const;
    virtual bool operator<(const Vehicle& other) const;
};

class Car : public Vehicle {
private:
    static constexpr double DEFAULT_BASE_RATE = 50.0;
    double insuranceFee;

public:
    Car(std::string id, std::string driver, bool available,
        int rentalDays, double insuranceFee);

    Car(const Car& other); 
    Car& operator=(const Car& other);

    double getBaseDailyRate() const override;

    double getAdditionalFees() const override;
    void displayInfo() const override;
    void enableGPS();
    Vehicle* clone() const override;
};

class Motorcycle : public Vehicle {
private:
    static constexpr double DEFAULT_BASE_RATE = 20.0;                                                                                               
    double helmetFee;

public:
    Motorcycle(std::string id, std::string driver, bool available,
               int rentalDays, double helmetFee);

    Motorcycle(const Motorcycle& other);
    Motorcycle& operator=(const Motorcycle& other);

    double getBaseDailyRate() const override;
    double getAdditionalFees() const override;
    void displayInfo() const override;
    void provideHelmet();
    Vehicle* clone() const override;
};

#endif
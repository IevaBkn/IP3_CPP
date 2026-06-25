/*
TRUCK CLASS DESCRIPTION

This class should inherit from Vehicle.

Fields:
- cargoWeight
- mileageFee

Methods:
- calculateRentalCost()
    Should calculate rental cost based on:
    base price + mileage fee + cargo surcharge

- displayInfo()
    Should print truck information

- clone()
    Should return deep polymorphic copy

Special behavior:
- if rentalDays < 2
  throw NotImplementedException

Additional method:
- loadCargo()

Expected usage:
Truck* t = new Truck(...);
t->loadCargo();

Vehicle* v = t;
v->calculateRentalCost();
*/
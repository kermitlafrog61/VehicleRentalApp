#include <iostream>
#include <cassert>
#include "rentalmanager.h"
#include "car.h"
#include "motorbike.h"

void test_costs()
{
    Car c("C99", "Test", "Model", 10.0, 24.5, 4);
    double cost = c.calculateCost(2.0, 50.0); // 2 hours, 50 km
    assert(cost > 0);
    std::cout << "[PASS] car cost calculation\n";
}

void test_rent_return()
{
    RentalManager rm;
    rm.addVehicle(std::make_shared<Car>("C10", "T", "M", 10.0, 24.5, 4));
    auto id = rm.rentVehicle("C10", "John Doe", "123456789");
    assert(!id.empty());
    bool ret = rm.returnVehicle(id, 30.0);
    assert(ret);
    std::cout << "[PASS] rent & return flow\n";
}

int main()
{
    test_costs();
    test_rent_return();
    std::cout << "All tests passed\n";
    return 0;
}
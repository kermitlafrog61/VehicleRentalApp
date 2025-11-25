#include "rentalmanager.h"
#include <algorithm>
#include <chrono>
#include <sstream>

void RentalManager::addVehicle(std::shared_ptr<Vehicle> v)
{
    vehicles_.push_back(std::move(v));
}

std::shared_ptr<Vehicle> RentalManager::findVehicleById(const std::string &id)
{
    auto it = std::find_if(vehicles_.begin(), vehicles_.end(), [&](auto &v)
                           { return v->getId() == id; });
    return (it != vehicles_.end()) ? *it : nullptr;
}

std::vector<std::shared_ptr<Vehicle>> RentalManager::listAvailableVehicles() const
{
    std::vector<std::shared_ptr<Vehicle>> out;
    for (const auto &v : vehicles_)
        if (v->available())
            out.push_back(v);
    return out;
}

std::string RentalManager::rentVehicle(
    const std::string &vehicleId,
    const std::string &customerName,
    const std::string &customerPhone,
    RentError &errorOut)
{
    errorOut = RentError::None;

    // validate customer name
    if (customerName.empty())
    {
        errorOut = RentError::InvalidCustomerName;
        return "";
    }

    // validate phone
    if (customerPhone.size() < 7 ||
        !std::all_of(customerPhone.begin(), customerPhone.end(), ::isdigit))
    {
        errorOut = RentError::InvalidCustomerPhone;
        return "";
    }

    // validate vehicle
    auto veh = findVehicleById(vehicleId);
    if (!veh)
    {
        errorOut = RentError::VehicleNotFound;
        return "";
    }
    if (!veh->available())
    {
        errorOut = RentError::VehicleNotAvailable;
        return "";
    }

    // passed validation → create rental
    Rental r;
    r.rentalId = "R" + std::to_string(++rentalCounter_);
    r.vehicleId = vehicleId;
    r.customerName = customerName;
    r.customerPhone = customerPhone;
    r.startTime = std::chrono::system_clock::now();
    r.endTime = r.startTime;

    rentals_.push_back(r);
    veh->setAvailable(false);

    return r.rentalId;
}

bool RentalManager::returnVehicle(const std::string &rentalId, double distanceKm, ReturnError &err)
{
    err = ReturnError::None;

    if (distanceKm < 0)
    {
        err = ReturnError::InvalidDistance;
        return false;
    }

    auto it = std::find_if(rentals_.begin(), rentals_.end(),
                           [&](const Rental &r)
                           { return r.rentalId == rentalId; });

    if (it == rentals_.end())
    {
        err = ReturnError::RentalNotFound;
        return false;
    }

    if (it->closed)
    {
        err = ReturnError::AlreadyClosed;
        return false;
    }

    // compute hours
    auto now = std::chrono::system_clock::now();
    double hours = std::chrono::duration<double>(now - it->startTime).count() / 3600.0;
    if (hours < 1)
        hours = 1.0;

    // find vehicle
    auto veh = findVehicleById(it->vehicleId);
    if (!veh)
        return false; // internal fatal error

    it->distanceKm = distanceKm;
    it->cost = veh->calculateCost(hours, distanceKm);
    it->endTime = now;
    it->closed = true;
    veh->setAvailable(true);

    return true;
}

std::vector<std::shared_ptr<Vehicle>> &RentalManager::vehicles() { return vehicles_; }
std::vector<Rental> &RentalManager::rentals() { return rentals_; }
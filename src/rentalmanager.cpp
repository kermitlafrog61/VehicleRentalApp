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

std::string RentalManager::rentVehicle(const std::string &vehicleId,
                                       const std::string &customerName,
                                       const std::string &customerPhone)
{
    auto veh = findVehicleById(vehicleId);
    if (!veh)
        return "";
    if (!veh->available())
        return "";

    Rental r;
    r.rentalId = "R" + std::to_string(++rentalCounter_);
    r.vehicleId = vehicleId;
    r.customerName = customerName;
    r.customerPhone = customerPhone;
    r.startTime = std::chrono::system_clock::now();
    r.endTime = r.startTime;
    r.distanceKm = 0.0;
    r.cost = 0.0;
    r.closed = false;

    rentals_.push_back(r);
    veh->setAvailable(false);
    return r.rentalId;
}

bool RentalManager::returnVehicle(const std::string &rentalId, double distanceKm)
{
    auto it = std::find_if(rentals_.begin(), rentals_.end(), [&](const Rental &r)
                           { return r.rentalId == rentalId; });
    if (it == rentals_.end())
        return false;
    if (it->closed)
        return false;

    it->endTime = std::chrono::system_clock::now();
    it->distanceKm = distanceKm;

    // compute hours
    std::chrono::duration<double> diff = it->endTime - it->startTime;
    double hours = diff.count() / 3600.0;
    if (hours < 1.0)
        hours = 1.0; // min 1 hour

    auto veh = findVehicleById(it->vehicleId);
    if (!veh)
        return false;

    it->cost = veh->calculateCost(hours, distanceKm);
    it->closed = true;
    if (veh)
        veh->setAvailable(true);
    return true;
}



std::vector<std::shared_ptr<Vehicle>> &RentalManager::vehicles() { return vehicles_; }
std::vector<Rental> &RentalManager::rentals() { return rentals_; }
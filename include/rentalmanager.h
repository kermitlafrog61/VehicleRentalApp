#ifndef RENTALMANAGER_H
#define RENTALMANAGER_H

#include <vector>
#include <memory>
#include <string>
#include <map>
#include "vehicle.h"
#include "rental.h"

enum class RentError
{
    None,
    VehicleNotFound,
    VehicleNotAvailable,
    InvalidCustomerName,
    InvalidCustomerPhone,
};

enum class ReturnError
{
    None,
    RentalNotFound,
    AlreadyClosed,
    InvalidDistance
};

class RentalManager
{
public:
    RentalManager() = default;
    ~RentalManager() = default;

    // Vehicle management
    void addVehicle(std::shared_ptr<Vehicle> v);
    std::shared_ptr<Vehicle> findVehicleById(const std::string &id);
    std::vector<std::shared_ptr<Vehicle>> listAvailableVehicles() const;

    // Rental operations
    std::string rentVehicle(const std::string &vehicleId,
                            const std::string &customerName,
                            const std::string &customerPhone,
                            RentError &errorOut);

    bool returnVehicle(const std::string &rentalId, double distanceKm, ReturnError &err);

    // Persistence helpers
    std::vector<std::shared_ptr<Vehicle>> &vehicles();
    std::vector<Rental> &rentals();

private:
    std::vector<std::shared_ptr<Vehicle>> vehicles_;
    std::vector<Rental> rentals_;
    int rentalCounter_ = 0;
};

#endif
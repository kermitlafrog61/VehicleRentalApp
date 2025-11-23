#include "car.h"
#include <sstream>

Car::Car(std::string id, std::string brand, std::string model, double baseHourRate, double baseKmRate, int seats)
    : Vehicle(std::move(id), std::move(brand), std::move(model), baseHourRate, baseKmRate), seats_(seats) {}

double Car::calculateCost(double hours, double km) const
{
    double cost = baseHourRate_ * hours + baseKmRate_ * km;
    if (hours >= 24)
        cost *= 0.95; // longer rental discount
    return cost;
}

std::string Car::toCSV() const
{
    ostringstream oss;
    oss << "CAR," << id_ << "," << brand_ << "," << model_ << "," << baseHourRate_ << "," << baseKmRate_ << "," << seats_ << "," << (isAvailable_ ? 1 : 0);
    return oss.str();
}

std::string Car::type() const { return "CAR"; }
int Car::getSeats() const { return seats_; }
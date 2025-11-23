#include "motorbike.h"
#include <sstream>

Motorbike::Motorbike(std::string id, std::string brand, std::string model, double baseHourRate, double baseKmRate, int engineCC)
    : Vehicle(std::move(id), std::move(brand), std::move(model), baseHourRate, baseKmRate), engineCC_(engineCC) {}

double Motorbike::calculateCost(double hours, double km) const
{
    double cost = baseHourRate_ * hours + baseKmRate_ * km;
    if (engineCC_ > 400)
        cost += 5.0; // extra for big engines
    return cost;
}

std::string Motorbike::toCSV() const
{
    ostringstream oss;
    oss << "BIKE," << id_ << "," << brand_ << "," << model_ << "," << baseHourRate_ << "," << baseKmRate_ << "," << engineCC_ << "," << (isAvailable_ ? 1 : 0);
    return oss.str();
}

std::string Motorbike::type() const { return "BIKE"; }
int Motorbike::getEngineCC() const { return engineCC_; }
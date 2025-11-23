#include "vehicle.h"

Vehicle::Vehicle(std::string id, std::string brand, std::string model, double baseHourRate, double baseKmRate)
    : id_(std::move(id)), brand_(std::move(brand)), model_(std::move(model)), baseHourRate_(baseHourRate), baseKmRate_(baseKmRate), isAvailable_(true) {}

std::string Vehicle::getId() const { return id_; }
std::string Vehicle::getBrand() const { return brand_; }
std::string Vehicle::getModel() const { return model_; }
double Vehicle::getBaseHourRate() const { return baseHourRate_; }
double Vehicle::getBaseKmRate() const { return baseKmRate_; }
bool Vehicle::available() const { return isAvailable_; }
void Vehicle::setAvailable(bool a) { isAvailable_ = a; }
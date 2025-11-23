#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

class Vehicle
{
public:
    Vehicle(string id, string brand, string model, double baseHourRate, double baseKmRate);
    virtual ~Vehicle() = default;

    string getId() const;
    string getBrand() const;
    string getModel() const;
    double getBaseHourRate() const;
    double getBaseKmRate() const;
    bool available() const;
    void setAvailable(bool available);

    virtual double calculateCost(double hours, double km) const = 0;
    virtual string toCSV() const = 0;
    virtual string type() const = 0;

protected:
    string id_;
    string brand_;
    string model_;
    double baseHourRate_;
    double baseKmRate_;
    bool isAvailable_;
};

#endif
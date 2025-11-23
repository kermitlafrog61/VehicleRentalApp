#ifndef CAR_H
#define CAR_H

#include "vehicle.h"
#include <string>
using namespace std;

class Car : public Vehicle
{
public:
    Car(string id, string brand, string model, double baseHourRate, double baseKmRate, int seats);

    double calculateCost(double hours, double km) const override;
    string toCSV() const override;
    string type() const override;
    int getSeats() const;

private:
    int seats_;
};

#endif
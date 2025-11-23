#ifndef MOTORBIKE_H
#define MOTORBIKE_H

#include "vehicle.h"
using namespace std;

class Motorbike : public Vehicle
{
public:
    Motorbike(string id, string brand, string model, double baseHourRate, double baseKmRate, int engineCC);

    double calculateCost(double hours, double km) const override;
    string toCSV() const override;
    string type() const override;

    int getEngineCC() const;

private:
    int engineCC_;
};

#endif // MOTORBIKE_H
// include/rental.h
#ifndef RENTAL_H
#define RENTAL_H

#include <string>
#include <chrono>

struct Rental
{
    std::string rentalId;
    std::string vehicleId;

    std::string customerName;
    std::string customerPhone;

    std::chrono::system_clock::time_point startTime;
    std::chrono::system_clock::time_point endTime;

    double distanceKm = 0.0;
    double cost = 0.0;
    bool closed = false;

    std::string toCSV() const;
    static Rental fromCSV(const std::string &line);
};

#endif
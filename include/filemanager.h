// FileManager.h
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>
#include <memory>
#include "vehicle.h"
#include "rental.h"

class FileManager
{
public:
    static bool saveVehiclesCSV(const std::string &filename, const std::vector<std::shared_ptr<Vehicle>> &vehicles);
    static bool loadVehiclesCSV(const std::string &filename, std::vector<std::shared_ptr<Vehicle>> &vehicles);

    static bool saveRentalsCSV(const std::string &filename, const std::vector<Rental> &rentals);
    static bool loadRentalsCSV(const std::string &filename, std::vector<Rental> &rentals);
};

#endif
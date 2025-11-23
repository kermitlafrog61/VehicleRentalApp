#include "filemanager.h"
#include "car.h"
#include "motorbike.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool FileManager::saveVehiclesCSV(const std::string &filename, const std::vector<std::shared_ptr<Vehicle>> &vehicles)
{
    std::ofstream ofs(filename);
    if (!ofs)
        return false;
    ofs << "type,id,brand,model,rateHour,rateKm,extra,available\n";
    for (const auto &v : vehicles)
    {
        ofs << v->toCSV() << "\n";
    }
    return true;
}

bool FileManager::loadVehiclesCSV(const std::string &filename, std::vector<std::shared_ptr<Vehicle>> &vehicles)
{
    std::ifstream ifs(filename);
    if (!ifs)
        return false;

    vehicles.clear(); // <<--- IMPORTANT: reset vector before loading

    std::string line;
    std::getline(ifs, line); // skip header

    while (std::getline(ifs, line))
    {
        if (line.empty())
            continue;

        std::istringstream iss(line);
        std::string type;
        std::getline(iss, type, ',');

        if (type == "CAR")
        {
            std::string id, brand, model, hrStr, kmStr, seatsStr, avail;
            std::getline(iss, id, ',');
            std::getline(iss, brand, ',');
            std::getline(iss, model, ',');
            std::getline(iss, hrStr, ',');
            std::getline(iss, kmStr, ',');
            std::getline(iss, seatsStr, ',');
            std::getline(iss, avail, ',');

            auto v = std::make_shared<Car>(
                id, brand, model,
                std::stod(hrStr),
                std::stod(kmStr),
                std::stoi(seatsStr));
            v->setAvailable(avail == "1");

            vehicles.push_back(v);
        }
        else if (type == "BIKE")
        {
            std::string id, brand, model, hrStr, kmStr, ccStr, avail;
            std::getline(iss, id, ',');
            std::getline(iss, brand, ',');
            std::getline(iss, model, ',');
            std::getline(iss, hrStr, ',');
            std::getline(iss, kmStr, ',');
            std::getline(iss, ccStr, ',');
            std::getline(iss, avail, ',');

            auto v = std::make_shared<Motorbike>(
                id, brand, model,
                std::stod(hrStr),
                std::stod(kmStr),
                std::stoi(ccStr));
            v->setAvailable(avail == "1");

            vehicles.push_back(v);
        }
        else
        {
            std::cerr << "Unknown vehicle type: " << type << "\n";
        }
    }

    return true;
}

bool FileManager::saveRentalsCSV(const std::string &filename, const std::vector<Rental> &rentals)
{
    std::ofstream ofs(filename);
    if (!ofs)
        return false;
    ofs << "rentalId,vehicleId,customerName,customerPhone,start,end,distance,cost,closed\n";
    for (const auto &r : rentals)
        ofs << r.toCSV() << "\n";
    return true;
}

bool FileManager::loadRentalsCSV(const std::string &filename, std::vector<Rental> &rentals)
{
    std::ifstream ifs(filename);
    if (!ifs)
        return false;

    rentals.clear(); // <-- IMPORTANT: remove old rentals first

    std::string line;
    std::getline(ifs, line); // skip header

    while (std::getline(ifs, line))
    {
        if (line.empty())
            continue;

        rentals.push_back(Rental::fromCSV(line));
    }

    return true;
}

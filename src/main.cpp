#include <iostream>
#include <memory>
#include <limits>
#include "rentalmanager.h"
#include "filemanager.h"
#include "car.h"
#include "motorbike.h"

using namespace std;

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
}

void showMenu()
{
    cout << "\n========= Vehicle Rental System =========\n";
    cout << "1. List all vehicles\n";
    cout << "2. Add Car\n";
    cout << "3. Add Motorbike\n";
    cout << "4. Rent a vehicle\n";
    cout << "5. Return a vehicle\n";
    cout << "6. Save data\n";
    cout << "7. Load data\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main()
{
    RentalManager manager;

    while (true)
    {
        showMenu();
        int choice;
        cin >> choice;

        if (!cin)
        {
            clearInput();
            continue;
        }

        if (choice == 0)
        {
            cout << "Exiting...\n";
            break;
        }

        if (choice == 1)
        {
            cout << "\n--- Vehicles ---\n";
            for (auto &v : manager.vehicles())
            {
                cout << v->type() << " | ID: " << v->getId()
                     << " | " << v->getBrand() << " " << v->getModel()
                     << " | Available: " << (v->available() ? "Yes" : "No")
                     << "\n";
            }
        }

        else if (choice == 2)
        {

            string id, brand, model;
            double hr, km;
            int seats;

            cout << "\n--- Add Car ---\n";
            cout << "Enter ID: ";
            cin >> id;
            if (id.empty() || id[0] != 'C')
            {
                id = string("C") + id;
            }
            cout << "Brand: ";
            cin >> brand;
            cout << "Model: ";
            cin >> model;
            cout << "Base hour rate: ";
            cin >> hr;
            cout << "Base km rate: ";
            cin >> km;
            cout << "Seats: ";
            cin >> seats;

            manager.addVehicle(make_shared<Car>(id, brand, model, hr, km, seats));
            cout << "Car added.\n";
        }

        else if (choice == 3)
        {
            string id, brand, model;
            double hr, km;
            int cc;

            cout << "\n--- Add Motorbike ---\n";
            cout << "Enter ID: ";
            cin >> id;
            if (id.empty() || id[0] != 'M')
            {
                id = string("M") + id;
            }
            cout << "Brand: ";
            cin >> brand;
            cout << "Model: ";
            cin >> model;
            cout << "Base hour rate: ";
            cin >> hr;
            cout << "Base km rate: ";
            cin >> km;
            cout << "Engine CC: ";
            cin >> cc;

            manager.addVehicle(make_shared<Motorbike>(id, brand, model, hr, km, cc));
            cout << "Motorbike added.\n";
        }

        else if (choice == 4)
        {

            string id, name, phone;
            cout << "\n--- Rent a Vehicle ---\n";
            cout << "Vehicle ID: ";
            cin >> id;
            cout << "Customer name: ";
            cin >> name;
            cout << "Phone: ";
            cin >> phone;

            RentError err;
            string rentalId = manager.rentVehicle(id, name, phone, err);

            if (err == RentError::VehicleNotFound)
                cout << "ERROR: Vehicle not found.\n";
            else if (err == RentError::VehicleNotAvailable)
                cout << "ERROR: Vehicle is not available.\n";
            else if (err == RentError::InvalidCustomerName)
                cout << "ERROR: Customer name cannot be empty.\n";
            else if (err == RentError::InvalidCustomerPhone)
                cout << "ERROR: Phone number must be numeric and at least 7 digits.\n";
            else
                cout << "Rental created! Rental ID: " << rentalId << "\n";
        }

        else if (choice == 5)
        {
            string rentalId;
            double km;

            cout << "Rental ID: ";
            cin >> rentalId;
            cout << "Distance traveled (km): ";
            cin >> km;

            ReturnError err;
            bool ok = manager.returnVehicle(rentalId, km, err);

            if (!ok)
            {
                if (err == ReturnError::RentalNotFound)
                    cout << "ERROR: Rental record not found.\n";
                else if (err == ReturnError::AlreadyClosed)
                    cout << "ERROR: Rental already closed.\n";
                else if (err == ReturnError::InvalidDistance)
                    cout << "ERROR: Distance must be >= 0.\n";
            }
            else
            {
                cout << "Vehicle returned successfully.\n";
            }
        }

        else if (choice == 6)
        {
            FileManager::saveVehiclesCSV("data/vehicles.csv", manager.vehicles());
            FileManager::saveRentalsCSV("data/rentals.csv", manager.rentals());
            cout << "Data saved.\n";
        }

        else if (choice == 7)
        {
            FileManager::loadVehiclesCSV("data/vehicles.csv", manager.vehicles());
            FileManager::loadRentalsCSV("data/rentals.csv", manager.rentals());
            cout << "Data loaded.\n";
        }

        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}

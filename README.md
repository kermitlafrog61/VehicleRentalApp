# Vehicle Rental System

This is Kimep Univeristy OOP Couse final project done by Islam Alybaev


## Features
- Add Vehicle – Add new vehicles to the rental system with details like name, type, hourly rate, and rate per km.
- Rent Vehicle – Rent a vehicle to a customer (name & phone) and track rental duration and distance.
- Return Vehicle – Process vehicle returns and calculate rental cost based on hourly rate and distance.
- Command Line UI-based – A clear GUI in your command line.


## Requirements
- C++17 compatible compiler
- CMake ≥ 3.25
- macOS, Linux, or Windows


## Installation

1. Clone the repository
```bash
git clone github.com/kermitlafrog61/VehicleRentalApp.git
cd VehicleRentalApp
```
2. Build the App
```bash
clang++ -std=gnu++14 -g -Iinclude src/*.cpp -o CarRentalApp
```

## Running app
```bash
./VehicleRentalApp
```


## Running Tests

Unit tests are included for core rental logic (e.g., rental calculations, vehicle management).

1. Build test
```bash
clang++ -std=gnu++14 tests/test_runner.cpp -g -Iinclude \                                
  src/car.cpp src/filemanager.cpp src/motorbike.cpp src/rental.cpp \
  src/rentalmanager.cpp src/vehicle.cpp \
  -o rental-test
```
2. Run tests
```bash
./rental-test
```

## Project Structure
VehicleRentalApp/
├── src/                 # Source files (mainwindow.cpp, main.cpp)
├── include/             # Header files
└── tests/               # Unit tests

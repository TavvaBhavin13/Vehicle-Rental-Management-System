#include <iostream>
#include <string>
using namespace std;

// Defining Vehicle class
class Vehicle {
protected:
    string model;
    double rentalRate;
    int seatingCapacity;

public:
    Vehicle(const string& _model, double rental_Rate, int seating_Capacity)
        : model(_model), rentalRate(rental_Rate), seatingCapacity(seating_Capacity) {}

    virtual double calculateRentalCost(int days) const {
        return rentalRate * days;
    }

    virtual void displayDetails() const {
        cout << "Model: " << model << "\n";
        cout << "Rental Rate: Rs " << rentalRate << " per day\n";
    }
};

// Defining Car class derived from Vehicle
class Car : public Vehicle {
public:
    Car(const string& _model, double rental_Rate, int seating_Capacity)
        : Vehicle(_model, rental_Rate, seating_Capacity) {}

    double calculateRentalCost(int days) const override {
        return rentalRate * days * 1.5;  // 50% increase for cars
    }

    void displayDetails() const override {
        Vehicle::displayDetails();
        cout << "Seating Capacity: " << seatingCapacity << "\n";
    }
};

// Defining Bike class derived from Vehicle
class Bike : public Vehicle {
public:
    // For bikes, fix seatingCapacity to 2
    Bike(const string& _model, double rental_Rate)
        : Vehicle(_model, rental_Rate, 2) {}

    double calculateRentalCost(int days) const override {
        return rentalRate * days * 1.2;  // 20% increase for bikes
    }

    void displayDetails() const override {
        Vehicle::displayDetails();
        cout << "Seating Capacity: " << seatingCapacity << "\n";
    }
};

// Template function to rent and generate invoice
template <class T>
void rentAndGenerateInvoice(const T& vehicle, int days) {
    cout << "\n-------- Invoice --------\n";
    vehicle.displayDetails();
    cout << "Rental Period: " << days << " days\n";
    double totalCost = vehicle.calculateRentalCost(days);
    cout << "Total Cost: Rs " << totalCost << "\n";
    cout << "-------------------------\n";
}

// Display car models based on seating capacity
void displayCarModels(int seatingCapacity) {
    if (seatingCapacity == 5) {
        cout << "1. Harrier\n";
        cout << "2. Baleno\n";
        cout << "3. Nexon\n";
        cout << "4. Virtus\n";
        cout << "5. Grand Vitara\n";
    }
    else if (seatingCapacity == 7) {
        cout << "1. Carnival\n";
        cout << "2. Fortuner\n";
        cout << "3. Innova\n";
        cout << "4. Safari\n";
        cout << "5. Carens\n";
    }
    else {
        cout << "No models available for this seating capacity.\n";
    }
}

// Get car model name based on seating capacity and user choice
string getCarModel(int seatingCapacity, int choice) {
    if (seatingCapacity == 5) {
        switch (choice) {
            case 1: return "Harrier";
            case 2: return "Baleno";
            case 3: return "Nexon";
            case 4: return "Virtus";
            case 5: return "Grand Vitara";
            default:
                cout << "Invalid choice.\n";
                exit(1);
        }
    }
    else if (seatingCapacity == 7) {
        switch (choice) {
            case 1: return "Carnival";
            case 2: return "Fortuner";
            case 3: return "Innova";
            case 4: return "Safari";
            case 5: return "Carens";
            default:
                cout << "Invalid choice.\n";
                exit(1);
        }
    }
    cout << "Invalid seating capacity.\n";
    exit(1);
}

// Display bike models
void displayBikeModels() {
    cout << "1. Access 125\n";
    cout << "2. Activa 5G\n";
    cout << "3. Jupiter\n";
    cout << "4. Duke\n";
    cout << "5. Royal Enfield\n";
    cout << "6. KTM\n";
}

// Get bike model based on user choice
string getBikeModel(int choice) {
    switch (choice) {
        case 1: return "Access 125";
        case 2: return "Activa 5G";
        case 3: return "Jupiter";
        case 4: return "Duke";
        case 5: return "Royal Enfield";
        case 6: return "KTM";
        default:
            cout << "Invalid choice.\n";
            exit(1);
    }
}

int main() {
    int vehicleType;

    do {
        cout << "Select Vehicle Type:\n";
        cout << "1. Car\n";
        cout << "2. Bike\n";
        cout << "3. Exit\n";
        cout << "Enter choice (1, 2, or 3): ";
        cin >> vehicleType;

        string model;
        double rentalRate;
        int rentalDays;
        int seatingCapacity;

        switch (vehicleType) {
            case 1: {
                cout << "Enter seating capacity for the Car (5 or 7): ";
                cin >> seatingCapacity;
                if (seatingCapacity == 5 || seatingCapacity == 7) {
                    cout << "Select Car Model:\n";
                    displayCarModels(seatingCapacity);
                    int carModelChoice;
                    cout << "Enter choice (1, 2, 3, 4, or 5): ";
                    cin >> carModelChoice;

                    model = getCarModel(seatingCapacity, carModelChoice);

                    cout << "Enter car rental rate per day: ";
                    cin >> rentalRate;

                    Car car(model, rentalRate, seatingCapacity);

                    cout << "Enter rental days for the car: ";
                    cin >> rentalDays;

                    rentAndGenerateInvoice(car, rentalDays);
                }
                else {
                    cout << "Invalid seating capacity. Please try again!\n";
                }
                break;
            }
            case 2: {
                cout << "Select Bike Model:\n";
                displayBikeModels();
                int bikeModelChoice;
                cout << "Enter choice (1, 2, 3, 4, 5, or 6): ";
                cin >> bikeModelChoice;

                model = getBikeModel(bikeModelChoice);

                cout << "Enter Bike rental rate per day: ";
                cin >> rentalRate;

                Bike bike(model, rentalRate);

                cout << "Enter rental days for the Bike: ";
                cin >> rentalDays;

                rentAndGenerateInvoice(bike, rentalDays);
                break;
            }
            case 3:
                cout << "Exiting the program. Thank you!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (vehicleType != 3);
    return 0;
}
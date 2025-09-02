#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

class Date {  // Renamed 'Day' to 'Date'
public:
    int date, month, year;

    Date(int d, int m, int y) : date(d), month(m), year(y) {}

    string getDateString() const {
        return to_string(date) + "/" + to_string(month) + "/" + to_string(year);
    }
};

class Car {
public:
    string model;
    string condition;
    bool isAvailable;
    string renter;
    Date rentUntil;  // Renamed 'Day' to 'Date'

    Car(const string& mdl, const string& cond)
        : model(mdl), condition(cond), isAvailable(true), rentUntil(0, 0, 0) {}

    void rent(const string& renterName, const Date& rentUntilDate) {
        isAvailable = false;
        renter = renterName;
        rentUntil = rentUntilDate;
    }

    void update(const string& newCondition) {
        condition = newCondition;
    }

    void printDetails() const {
    cout << "Model: " << model << endl;
    cout << "Condition: " << condition << endl;
    cout << "Available: " << (isAvailable ? "Yes" : "No") << endl;
    if (!isAvailable) {
        cout << "Rented by: " << renter << " until: " << rentUntil.getDateString() << endl;
    }
}
};

class CarDatabase {
public:
    vector<Car> cars;

    void loadDatabase() {
        ifstream file("car_database.csv");
        string line;

        while (getline(file, line)) {
            istringstream iss(line);
            string model, condition, available, renter, rentUntil;
            getline(iss, model, ',');
            getline(iss, condition, ',');
            getline(iss, available, ',');
            getline(iss, renter, ',');
            getline(iss, rentUntil, ',');

            Date rentUntilDate(0, 0, 0);
            if (available == "0") {
                istringstream dateStream(rentUntil);
                int date, month, year;
                dateStream >> date >> month >> year;
                rentUntilDate = Date(date, month, year);
            }

            cars.push_back(Car(model, condition));
            Car& car = cars.back();
            car.isAvailable = (available == "1");
            car.renter = renter;
            car.rentUntil = rentUntilDate;
        }

        file.close();
    }

    void saveDatabase() const {
        ofstream file("car_database.csv");
        for (size_t i = 0; i < cars.size(); ++i) {
            const Car& car = cars[i];
            file << car.model << ',' << car.condition << ',' << car.isAvailable << ',' << car.renter << ',';
            if (!car.isAvailable) {
                file << car.rentUntil.getDateString();
            }
            file << '\n';
        }
        file.close();
    }

    void addCar(const string& model, const string& condition) {
        cars.push_back(Car(model, condition));
    }

    void deleteCar(const string& model) {
        for (size_t i = 0; i < cars.size(); ++i) {
            if (cars[i].model == model) {
                cars.erase(cars.begin() + i);
                break;
            }
        }
    }

    void updateCar(const string& model, const string& newCondition) {
        for (size_t i = 0; i < cars.size(); ++i) {
            if (cars[i].model == model) {
                cars[i].update(newCondition);
                break;
            }
        }
    }

    void searchCar(const string& model) const {
        for (size_t i = 0; i < cars.size(); ++i) {
            if (cars[i].model == model) {
                cars[i].printDetails();
                return;
            }
        }
        cout << "Car not found in the database." << endl;
    }

    void printCarList() const {
    if (cars.empty()) {
        cout << "No cars in the database.\n";
        return;
    }

    cout << "List of Cars:\n";
    cout << "------------------------\n";
    for (const Car& car : cars) {
        car.printDetails();
        cout << "------------------------\n";
    }
}
};

int main() {
    CarDatabase carDB;
    carDB.loadDatabase();

    int option;
    do {
        cout << "Options:\n";
        cout << "1. See the list of cars\n";
        cout << "2. Rent a car\n";
        cout << "3. Add a car\n";
        cout << "4. Update a car\n";
        cout << "5. Delete a car\n";
        cout << "6. Search a car\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> option;

        switch (option) {
            case 1:
                carDB.printCarList();
                break;

            case 2: {
                string model;
                cout << "Enter the model of the car you want to rent: ";
                cin >> model;

                bool carFound = false;
                for (size_t i = 0; i < carDB.cars.size(); ++i) {
                    if (carDB.cars[i].model == model && carDB.cars[i].isAvailable) {
                        carFound = true;
                        string renterName;
                        cout << "Enter your name: ";
                        cin >> renterName;

                        int date, month, year;
                        cout << "Enter the rental date (date month year): ";
                        cin >> date >> month >> year;

                        Date rentUntilDate(date, month, year);
                        carDB.cars[i].rent(renterName, rentUntilDate);
                        carDB.cars[i].rentUntil.date = date;
                        carDB.cars[i].rentUntil.month = month;
                        carDB.cars[i].rentUntil.year = year;
                        cout << "Car rented successfully!\n";
                        carDB.saveDatabase();
                        break;
                    }
                }

                if (!carFound) {
                    cout << "Car not available for rent or not found.\n";
                }
                break;
            }

            case 3: {
                string model, condition;
                cout << "Enter the model of the car: ";
                cin >> model;
                cout << "Enter the condition of the car: ";
                cin >> condition;

                carDB.addCar(model, condition);
                cout << "Car added successfully!\n";
                carDB.saveDatabase();
                break;
            }

            case 4: {
                string model, newCondition;
                cout << "Enter the model of the car you want to update: ";
                cin >> model;
                cout << "Enter the new condition of the car: ";
                cin >> newCondition;

                carDB.updateCar(model, newCondition);
                cout << "Car updated successfully!\n";
                carDB.saveDatabase();
                break;
            }

            case 5: {
                string model;
                cout << "Enter the model of the car you want to delete: ";
                cin >> model;

                carDB.deleteCar(model);
                cout << "Car deleted successfully!\n";
                carDB.saveDatabase();
                break;
            }

            case 6: {
                string model;
                cout << "Enter the model of the car you want to search: ";
                cin >> model;

                carDB.searchCar(model);
                break;
            }
            case 7: {
    string model;
    cout << "Enter the model of the car you want to return: ";
    cin >> model;

    bool carFound = false;
    for (size_t i = 0; i < carDB.cars.size(); ++i) {
        if (carDB.cars[i].model == model && !carDB.cars[i].isAvailable) {
            carFound = true;

            cout << "Car returned successfully!\n";
            // Mark the car as available and clear renter information
            carDB.cars[i].isAvailable = true;
            carDB.cars[i].renter = "";
            carDB.cars[i].rentUntil = Date(0, 0, 0);

            carDB.saveDatabase();
            break;
        }
    }

    if (!carFound) {
        cout << "Car not found or not rented.\n";
    }
    break;
}
            case 8:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid option. Please try again.\n";
        }

    } while (option != 8);

    return 0;
}

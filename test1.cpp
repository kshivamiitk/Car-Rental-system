#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

class Date {
public:
    int day, month, year;

    Date() : day(0), month(0), year(0) {}

    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    string getDateString() const {
        return to_string(day) + "/" + to_string(month) + "/" + to_string(year);
    }

    int calculateDifference(const Date& other) const {
        int days1 = day + month * 30 + year * 365;
        int days2 = other.day + other.month * 30 + other.year * 365;

        return days2 - days1;
    }
};

class Customer;  // Forward declaration

class Car {
public:
    string model;
    string condition;
    bool isAvailable;
    string renter;
    Date rentUntil;

    Car(const string& mdl, const string& cond)
        : model(mdl), condition(cond), isAvailable(true), rentUntil(0, 0, 0) {}

    void rent(const string& renterName, const Date& rentUntilDate) {
        isAvailable = false;
        renter = renterName;
        rentUntil = rentUntilDate;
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

class CustomerDatabase;  // Forward declaration

class CarDatabase {
public:
    vector<Car> cars;

    void rentCar(const string& customerName, const string& customerId, const string& carModel, const Date& returnDate);

    void loadDatabase();

    void saveDatabase() const;

    void printCarList() const;

private:
    void updateCustomerRentedCar(const string& customerId, const string& carModel, const Date& returnDate);

    Customer* getCustomerById(const string& id);
};


class Customer {
public:
    string name;
    string id;
    string password;
    double fineDue;
    string rentedCar;
    Date rentUntil;
    string record;

    Customer(const string& n, const string& i, const string& p)
        : name(n), id(i), password(p), fineDue(0), rentedCar("nil"), record("Average") {}

    double calculateFine(const Date& currentDate) const {
        int daysOverdue = rentUntil.calculateDifference(currentDate);
        return max(0, daysOverdue) * 100.0;
    }

    void viewRentedCar() const {
        if (rentedCar != "nil") {
            cout << "You are currently renting a car with model: " << rentedCar << endl;
            cout << "Return date: " << rentUntil.getDateString() << endl;
        } else {
            cout << "You are not currently renting any car.\n";
        }
    }
};

class CustomerDatabase {
private:
    vector<Customer> customers;

public:
    void readCustomersFromFile();

    void writeCustomersToFile() const;

    void addCustomer(const Customer& customer);

    void rentCar(const string& customerId, const string& carModel, const Date& returnDate);

    Customer* getCustomerById(const string& id);

    Customer* getCustomerByName(const string& name);

    void deleteCustomer(const string& name, const string& id);

    void updateCustomer(const string& id, const string& newName, const string& newRecord);

    void searchCustomer(const string& id) const;

    struct CustomerIdComparator {
        string name;
        string id;

        CustomerIdComparator(const string& n, const string& i) : name(n), id(i) {}

        bool operator()(const Customer& customer) const {
            return customer.name == name && customer.id == id;
        }
    };
};

CarDatabase carDB;
CustomerDatabase customerDatabase;

int main() {
    customerDatabase.readCustomersFromFile();
    carDB.loadDatabase();

    int option1;

    do {
        cout << "*********** Welcome dear customer ************\n";
        cout << "Options:\n";
        cout << "1. New customer - Sign up\n";
        cout << "2. Existing customer - Login\n";
        cout << "3. See the list of cars\n";
        cout << "4. See fine\n";
        cout << "5. Renting a car\n";
        cout << "6. View rented car\n";
        cout << "7. Return a car\n";
        cout << "8. Exit\n";

        cout << "Tell option: ";
        cin >> option1;

        switch (option1) {
            case 1: {
                // New customer sign up logic
                string name, id, password;
                cout << "Enter your name: ";
                cin >> name;
                cout << "Enter your ID: ";
                cin >> id;
                cout << "Enter your password: ";
                cin >> password;

                Customer newCustomer(name, id, password);
                customerDatabase.addCustomer(newCustomer);
                break;
            }
            case 2: {
                // Existing customer login logic
                string id, password;
                cout << "Enter your ID: ";
                cin >> id;
                cout << "Enter your password: ";
                cin >> password;

                Customer* customer = customerDatabase.getCustomerById(id);
                if (customer != nullptr) {
                    // Implement customer actions here
                    cout << "Customer found. Implement customer actions here...\n\n";
                } else {
                    cout << "Customer not found. Please sign up.\n\n";
                }
                break;
            }
            case 3: {
                // Display list of cars logic
                carDB.printCarList();
                break;
            }
            case 4: {
                // See fine logic
                string name, id;
                cout << "Enter your name: ";
                cin >> name;
                cout << "Enter your ID: ";
                cin >> id;

                Customer* customer = customerDatabase.getCustomerById(id);
                if (customer != nullptr) {
                    Date currentDate;
                    cout << "Enter the date today (dd, mm, yyyy)\n";
                    cout << "Enter the day: ";
                    cin >> currentDate.day;
                    cout << "Enter the month: ";
                    cin >> currentDate.month;
                    cout << "Enter the year: ";
                    cin >> currentDate.year;

                    double fine = customer->calculateFine(currentDate);
                    cout << "Fine for " << customer->name << " (ID: " << customer->id << ") is Rs. " << fine << "\n\n";
                } else {
                    cout << "Customer not found. Please sign up.\n\n";
                }
                break;
            }
            case 5: {
                // Renting a car logic
                string customerName, carModel;
                Date returnDate;

                cout << "Enter your name: ";
                cin >> customerName;

                Customer* customer = customerDatabase.getCustomerByName(customerName);

                if (customer == nullptr) {
                    cout << "Customer not found in the database.\n\n";
                    break;
                }

                carDB.printCarList();

                if (customer->record == "Average") {
                    // Allow an average customer to rent only one car
                    if (customer->rentedCar != "nil") {
                        cout << "You already have a car rented. Return it first before renting another.\n\n";
                        break;
                    }

                    cout << "Enter the model of the car you want to rent: ";
                    cin >> carModel;

                    // Validate if the entered car model is available for rent
                    bool validCarModel = false;
                    for (const auto& car : carDB.cars) {
                        if (car.model == carModel && car.isAvailable) {
                            validCarModel = true;
                            break;
                        }
                    }

                    if (!validCarModel) {
                        cout << "Invalid car model or not available for rent.\n\n";
                        break;
                    }

                    // Get the return date from the user
                    cout << "Enter the return date (dd, mm, yyyy)\n";
                    cout << "Enter the day: ";
                    cin >> returnDate.day;
                    cout << "Enter the month: ";
                    cin >> returnDate.month;
                    cout << "Enter the year: ";
                    cin >> returnDate.year;

                    // Rent the car and update the customer's rented car information
                    carDB.rentCar(customer->name, customer->id, carModel, returnDate);

                    // Update the customer's rented car information in the customer database
                    customer->rentedCar = carModel;
                    customer->rentUntil = returnDate;
                    customerDatabase.writeCustomersToFile();
                } else if (customer->record == "Good") {
                    // Allow a good customer to rent any number of cars
                    cout << "Enter the model of the car you want to rent: ";
                    cin >> carModel;

                    // Validate if the entered car model is available for rent
                    bool validCarModel = false;
                    for (const auto& car : carDB.cars) {
                        if (car.model == carModel && car.isAvailable) {
                            validCarModel = true;
                            break;
                        }
                    }

                    if (!validCarModel) {
                        cout << "Invalid car model or not available for rent.\n\n";
                        break;
                    }

                    // Get the return date from the user
                    cout << "Enter the return date (dd, mm, yyyy)\n";
                    cout << "Enter the day: ";
                    cin >> returnDate.day;
                    cout << "Enter the month: ";
                    cin >> returnDate.month;
                    cout << "Enter the year: ";
                    cin >> returnDate.year;

                    // Rent the car and update the customer's rented car information
                    carDB.rentCar(customer->name, customer->id, carModel, returnDate);

                    // Update the customer's rented car information in the customer database
                    customer->rentedCar = carModel;
                    customer->rentUntil = returnDate;
                    customerDatabase.writeCustomersToFile();
                } else if (customer->record == "Poor") {
                    // Disallow a poor customer from renting any car
                    cout << "Sorry, you are not eligible to rent a car due to a poor record.\n\n";
                    break;
                }

                break;
            }

            case 6: {
                // View rented car logic
                string customername;
                cout << "Enter your name: ";
                cin >> customername;

                Customer* customer = customerDatabase.getCustomerByName(customername);
                if (customer != nullptr) {
                    customer->viewRentedCar();
                } else {
                    cout << "Customer not found. Please sign up.\n\n";
                }
                break;
            }

            case 7: {
                // Returning a car logic
                string name, id;
                cout << "Enter your name: ";
                cin >> name;
                cout << "Enter your ID: ";
                cin >> id;

                Customer* customer = customerDatabase.getCustomerById(id);
                if (customer == nullptr) {
                    cout << "Invalid customer";
                    break;
                }

                string model;
                cout << "Enter the model of the car you want to return: ";
                cin >> model;

                // Validate if the entered car model is valid
                bool validCarModel = false;
                for (const auto& car : carDB.cars) {
                    if (car.model == model && !car.isAvailable && car.renter == customer->name) {
                        validCarModel = true;
                        break;
                    }
                }

                if (!validCarModel) {
                    cout << "Invalid car model or you do not have this car rented.\n\n";
                    break;
                }

                // Calculate the fine, if any
                Date currentDate;
                cout << "Enter the date today (dd, mm, yyyy)\n";
                cout << "Enter the day: ";
                cin >> currentDate.day;
                cout << "Enter the month: ";
                cin >> currentDate.month;
                cout << "Enter the year: ";
                cin >> currentDate.year;

                double fine = customer->calculateFine(currentDate);

                // Display fine, if applicable
                if (fine > 0) {
                    cout << "You have a fine of Rs. " << fine << ". Please clear your dues to complete the return process.\n\n";
                    break;
                }

                // Return the car and update information in both databases
                for (auto& car : carDB.cars) {
                    if (car.model == model && !car.isAvailable && car.renter == customer->name) {
                        car.isAvailable = true;
                        car.renter = "";
                        car.rentUntil = Date(0, 0, 0);
                        carDB.saveDatabase();

                        // Update the customer's rented car information in the customer database
                        customer->rentedCar = "nil";
                        customer->rentUntil = Date(0, 0, 0);
                        customerDatabase.writeCustomersToFile();

                        cout << "Car returned successfully.\n\n";
                        break;
                    }
                }

                break;
            }

            case 8: {
                // Exit logic
                break;
            }

            default:
                cout << "Invalid option. Please choose a valid option.\n\n";
                break;
        }

    } while (option1 != 8);

    return 0;
}

Date getUserInputDate() {
    int day, month, year;
    cout << "Enter day: ";
    cin >> day;
    cout << "Enter month: ";
    cin >> month;
    cout << "Enter year: ";
    cin >> year;

    return Date(day, month, year);
}

void CarDatabase::loadDatabase() {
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
        if (rentUntil != "nil") {
            istringstream dateStream(rentUntil);
            string day, month, year;
            getline(dateStream, day, '/');
            getline(dateStream, month, '/');
            getline(dateStream, year, '/');
            rentUntilDate = Date(stoi(day), stoi(month), stoi(year));
        }

        cars.emplace_back(model, condition);
        Car& car = cars.back();
        car.isAvailable = (available == "1");
        car.renter = renter;
        car.rentUntil = rentUntilDate;
    }

    file.close();
}

void CarDatabase::rentCar(const string& customerName, const string& customerId, const string& carModel, const Date& returnDate) {
    for (auto& car : cars) {
        if (car.model == carModel && car.isAvailable) {
            car.rent(customerName, returnDate);
            saveDatabase();
            updateCustomerRentedCar(customerId, carModel, returnDate);
            break;
        }
    }
}

void CarDatabase::printCarList() const {
    cout << "List of cars available for rent:\n";
    for (const auto& car : cars) {
        cout << "Model: " << car.model << ", Condition: " << car.condition << ", Available: " << (car.isAvailable ? "Yes" : "No") << "\n";
    }
    cout << "\n";
}

void CarDatabase::updateCustomerRentedCar(const string& customerId, const string& carModel, const Date& returnDate) {
    Customer* customer = customerDatabase.getCustomerById(customerId);
    if (customer != nullptr) {
        customer->rentedCar = carModel;
        customer->rentUntil = returnDate;
        customerDatabase.writeCustomersToFile();
    }
}

void CarDatabase::saveDatabase() const {
    ofstream file("car_database.csv");

    for (const auto& car : cars) {
        file << car.model << "," << car.condition << "," << (car.isAvailable ? "1" : "0") << "," << car.renter << ",";

        if (car.isAvailable) {
            file << "nil";
        } else {
            file << car.rentUntil.getDateString();
        }

        file << "\n";
    }

    file.close();
}

void CustomerDatabase::readCustomersFromFile() {
    ifstream file("customer_database.csv");
    string line;

    while (getline(file, line)) {
        istringstream iss(line);
        string name, id, password, fineDue, rentedCar, rentUntil, record;
        getline(iss, name, ',');
        getline(iss, id, ',');
        getline(iss, password, ',');
        getline(iss, fineDue, ',');
        getline(iss, rentedCar, ',');
        getline(iss, rentUntil, ',');
        getline(iss, record, ',');

        Date rentUntilDate(0, 0, 0);
        if (rentUntil != "nil") {
            istringstream dateStream(rentUntil);
            string day, month, year;
            getline(dateStream, day, '/');
            getline(dateStream, month, '/');
            getline(dateStream, year, '/');
            rentUntilDate = Date(stoi(day), stoi(month), stoi(year));
        }

        Customer newCustomer(name, id, password);
        newCustomer.fineDue = stod(fineDue);
        newCustomer.rentedCar = rentedCar;
        newCustomer.rentUntil = rentUntilDate;
        newCustomer.record = record;

        customers.push_back(newCustomer);
    }

    file.close();
}

void CustomerDatabase::writeCustomersToFile() const {
    ofstream file("customer_database.csv");

    for (const auto& customer : customers) {
        file << customer.name << "," << customer.id << "," << customer.password << "," << customer.fineDue << ","
             << customer.rentedCar << ",";

        if (customer.rentUntil.day == 0 && customer.rentUntil.month == 0 && customer.rentUntil.year == 0) {
            file << "nil";
        } else {
            file << customer.rentUntil.getDateString();
        }

        file << "," << customer.record << "\n";
    }

    file.close();
}

void CustomerDatabase::addCustomer(const Customer& customer) {
    customers.push_back(customer);
    writeCustomersToFile();
}

void CustomerDatabase::rentCar(const string& customerId, const string& carModel, const Date& returnDate) {
    for (auto& customer : customers) {
        if (customer.id == customerId) {
            customer.rentedCar = carModel;
            customer.rentUntil = returnDate;
            writeCustomersToFile();
            break;
        }
    }
}

Customer* CustomerDatabase::getCustomerById(const string& id) {
    for (auto& customer : customers) {
        if (customer.id == id) {
            return &customer;
        }
    }
    return nullptr;
}

Customer* CustomerDatabase::getCustomerByName(const string& name) {
    for (auto& customer : customers) {
        if (customer.name == name) {
            return &customer;
        }
    }
    return nullptr;
}

void CustomerDatabase::deleteCustomer(const string& name, const string& id) {
    auto it = remove_if(customers.begin(), customers.end(), CustomerIdComparator(name, id));
    customers.erase(it, customers.end());
    writeCustomersToFile();
}

void CustomerDatabase::updateCustomer(const string& id, const string& newName, const string& newRecord) {
    for (auto& customer : customers) {
        if (customer.id == id) {
            customer.name = newName;
            customer.record = newRecord;
            writeCustomersToFile();
            break;
        }
    }
}

void CustomerDatabase::searchCustomer(const string& id) const {
    for (const auto& customer : customers) {
        if (customer.id == id) {
            cout << "Customer found:\n";
            cout << "Name: " << customer.name << "\n";
            cout << "ID: " << customer.id << "\n";
            cout << "Fine Due: " << customer.fineDue << "\n";
            cout << "Rented Car: " << customer.rentedCar << "\n";
            cout << "Rent Until: " << customer.rentUntil.getDateString() << "\n";
            cout << "Record: " << customer.record << "\n\n";
            return;
        }
    }

    cout << "Customer not found.\n\n";
}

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

    int calculateDifference(const Date& other) const {
        int days1 = day + month * 30 + year * 365;
        int days2 = other.day + other.month * 30 + other.year * 365;

        return days1 - days2;
    }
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
};

class CustomerDatabase {
private:
    vector<Customer> customers;

public:
    void readCustomersFromFile();
    void writeCustomersToFile() const;
    void addCustomer(const Customer& customer);
    void deleteCustomer(const string& name, const string& id);
    void updateCustomer(const string& id, const string& newName, const string& newRecord);
    void searchCustomer(const string& id) const;
    Customer* getCustomerById(const string& id);

private:
    struct CustomerIdComparator {
        string name;
        string id;

        CustomerIdComparator(const string& n, const string& i) : name(n), id(i) {}

        bool operator()(const Customer& customer) const {
            return customer.name == name && customer.id == id;
        }
    };
};




Date getUserInputDate();

int main() {
    CustomerDatabase customerDatabase;
   
    customerDatabase.readCustomersFromFile();
    

    int choice;
    while (choice != 7) {
        cout << "Options:\n";
        cout << "1. New customer - Sign up\n";
        cout << "2. Existing customer - Login\n";
        cout << "3. Delete a customer\n";
        cout << "4. Update a customer\n";
        cout << "5. Add a customer\n";
        cout << "6. See fine\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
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
                string id, password;
                cout << "Enter your ID: ";
                cin >> id;
                cout << "Enter your password: ";
                cin >> password;

                Customer* customer = customerDatabase.getCustomerById(id);
                if (customer != nullptr) {
                    cout << "Customer found. Implement customer actions here...\n\n";
                } else {
                    cout << "Customer not found. Please sign up.\n\n";
                }
                break;
            }

            case 3: {
                string name, id;
                cout << "Enter the name of the customer you want to delete: ";
                cin >> name;
                cout << "Enter the ID of the customer you want to delete: ";
                cin >> id;

                customerDatabase.deleteCustomer(name, id);
                break;
            }

            case 4: {
                string id, newName, newRecord;
                cout << "Enter the ID of the customer you want to update: ";
                cin >> id;
                cout << "Enter the new name for the customer: ";
                cin >> newName;
                cout << "Enter the new record for the customer (Good/Average/Poor): ";
                cin >> newRecord;

                customerDatabase.updateCustomer(id, newName, newRecord);
                break;
            }

            case 5: {
                string name, id, password, record;
                cout << "Enter the name of the new customer: ";
                cin >> name;
                cout << "Enter the ID of the new customer: ";
                cin >> id;
                cout << "Enter the password for the new customer: ";
                cin >> password;
                cout << "Enter the record for the new customer (Good/Average/Poor): ";
                cin >> record;

                Customer newCustomer(name, id, password);
                newCustomer.record = record;
                customerDatabase.addCustomer(newCustomer);
                break;
            }

            case 6: {
                string name, id;
                cout << "Enter your name: ";
                cin >> name;
                cout << "Enter your ID: ";
                cin >> id;

                Customer* customer = customerDatabase.getCustomerById(id);
                if (customer != nullptr) {
                    Date currentDate = getUserInputDate();
                    double fine = customer->calculateFine(currentDate);
                    cout << "Fine for " << customer->name << " (ID: " << customer->id << ") is Rs. " << fine*100 << "\n\n";
                } else {
                    cout << "Customer not found. Please sign up.\n\n";
                }
                break;
            }

            case 7:
                cout << "Exiting the program.\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }

    return 0;
}

// Function to get user input for date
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

void CustomerDatabase::readCustomersFromFile() {
    ifstream file("customer_database.csv");
    if (file.is_open()) {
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

            Customer customer(name, id, password);

            try {
                // Convert fineDue to double
                customer.fineDue = stod(fineDue);
            } catch (const invalid_argument& e) {
                cerr << "Error converting fineDue to double: " << e.what() << endl;
                continue;  // Skip this customer if conversion fails
            }

            customer.rentedCar = rentedCar;

            if (rentUntil != "nil") {
                istringstream dateStream(rentUntil);
                int day, month, year;
                dateStream >> day >> month >> year;
                customer.rentUntil = Date(day, month, year);
            }

            customer.record = record;

            customers.push_back(customer);
        }
        file.close();
    }
}


void CustomerDatabase::writeCustomersToFile() const {
    ofstream file("customer_database.csv");
    if (file.is_open()) {
        for (const auto& customer : customers) {
            file << customer.name << ',' << customer.id << ',' << customer.password << ','
                 << customer.fineDue << ',' << customer.rentedCar << ',';
            if (customer.rentUntil.day == 0) {
                file << "nil";
            } else {
                file << customer.rentUntil.day << ' ' << customer.rentUntil.month << ' ' << customer.rentUntil.year;
            }
            file << ',' << customer.record << '\n';
        }
        file.close();
    }
}

void CustomerDatabase::addCustomer(const Customer& customer) {
    customers.push_back(customer);
    cout << "Customer added successfully.\n\n";
    writeCustomersToFile();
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
            cout << "Customer updated successfully.\n\n";
            writeCustomersToFile();
            return;
        }
    }

    cout << "Customer not found in the database.\n\n";
}

void CustomerDatabase::searchCustomer(const string& id) const {
    for (const auto& customer : customers) {
        if (customer.id == id) {
            cout << "Name: " << customer.name << ", ID: " << customer.id << ", Record: " << customer.record << endl;
            return;
        }
    }

    cout << "Customer not found in the database.\n\n";
}

Customer* CustomerDatabase::getCustomerById(const string& id) {
    for (auto& customer : customers) {
        if (customer.id == id) {
            return &customer;
        }
    }

    return nullptr;
}


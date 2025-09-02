class Employee {
public:
    string name;
    string id;
    string password;
    double fineDue;
    string rentedCar;
    Date rentUntil;
    string record;

    Employee(const string& n, const string& i, const string& p)
        : name(n), id(i), password(p), fineDue(0), rentedCar("nil"), record("Average") {}

    double calculateFine(const Date& currentDate) const {
        int daysOverdue = rentUntil.calculateDifference(currentDate);
        return max(0, daysOverdue) * 100.0;  
    }
};

class EmployeeDatabase {
private:
    vector<Employee> employees;

public:
    void readEmployeesFromFile();
    void writeEmployeesToFile() const;
    void addEmployee(const Employee& employee);
    void deleteEmployee(const string& name, const string& id);
    void updateEmployee(const string& id, const string& newName, const string& newRecord);
    void searchEmployee(const string& id) const;
    Employee* getEmployeeById(const string& id);
    void rentCar(const string& employeeId, const string& carModel, const Date& returnDate) {
    for (auto& employee : employees) {
        if (employee.id == employeeId) {
            employee.rentedCar = carModel;
            employee.rentUntil = returnDate;
            writeEmployeesToFile();
            cout << "Car rented successfully.\n\n";
            return;
        }
    }

    cout << "Employee not found in the database.\n\n";
}
private:
    struct EmployeeIdComparator {
        string name;
        string id;

        EmployeeIdComparator(const string& n, const string& i) : name(n), id(i) {}

        bool operator()(const Employee& employee) const {
            return employee.name == name && employee.id == id;
        }
    };
};

Date getUserInputDate();

int main() {
    EmployeeDatabase employeeDatabase;
   
    employeeDatabase.readEmployeesFromFile();
    CarDatabase carDB;
    carDB.loadDatabase();

    int choice;
    while (choice != 7) {
        cout << "Options:\n";
        cout << "1. New employee - Sign up\n";
        cout << "2. Existing employee - Login\n";
        cout << "3. Delete an employee\n";
        cout << "4. Update an employee\n";
        cout << "5. Add an employee\n";
        cout << "6. See fine\n";
        cout << "7. Exit\n";
        cout<<"8. Renting a car\n";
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

                Employee newEmployee(name, id, password);
                employeeDatabase.addEmployee(newEmployee);
                break;
            }

            case 2: {
                string id, password;
                cout << "Enter your ID: ";
                cin >> id;
                cout << "Enter your password: ";
                cin >> password;

                Employee* employee = employeeDatabase.getEmployeeById(id);
                if (employee != nullptr) {
                    cout << "Employee found. Implement employee actions here...\n\n";
                } else {
                    cout << "Employee not found. Please sign up.\n\n";
                }
                break;
            }

            case 3: {
                string name, id;
                cout << "Enter the name of the employee you want to delete: ";
                cin >> name;
                cout << "Enter the ID of the employee you want to delete: ";
                cin >> id;

                employeeDatabase.deleteEmployee(name, id);
                break;
            }

            case 4: {
                string id, newName, newRecord;
                cout << "Enter the ID of the employee you want to update: ";
                cin >> id;
                cout << "Enter the new name for the employee: ";
                cin >> newName;
                cout << "Enter the new record for the employee (Good/Average/Poor): ";
                cin >> newRecord;

                employeeDatabase.updateEmployee(id, newName, newRecord);
                break;
            }

            case 5: {
                string name, id, password, record;
                cout << "Enter the name of the new employee: ";
                cin >> name;
                cout << "Enter the ID of the new employee: ";
                cin >> id;
                cout << "Enter the password for the new employee: ";
                cin >> password;
                cout << "Enter the record for the new employee (Good/Average/Poor): ";
                cin >> record;

                Employee newEmployee(name, id, password);
                newEmployee.record = record;
                employeeDatabase.addEmployee(newEmployee);
                break;
            }

            case 6: {
                string name, id;
                cout << "Enter your name: ";
                cin >> name;
                cout << "Enter your ID: ";
                cin >> id;

                Employee* employee = employeeDatabase.getEmployeeById(id);
                if (employee != nullptr) {
                    Date currentDate = getUserInputDate();
                    double fine = employee->calculateFine(currentDate);
                    cout << "Fine for " << employee->name << " (ID: " << employee->id << ") is Rs. " << fine << "\n\n";
                } else {
                    cout << "Employee not found. Please sign up.\n\n";
                }
                break;
            }

            case 7:
                cout << "Exiting the program.\n";
                break;
            case 8: {
                string employeeId, carModel;
                Date returnDate;

                cout << "Enter your ID: ";
                cin >> employeeId;

                Employee* employee = employeeDatabase.getEmployeeById(employeeId);

                if (employee == nullptr) {
                    cout << "Employee not found in the database.\n\n";
                    break;
                }

                if (employee->record == "Average") {
                    // Allow an average employee to rent only one car
                    if (employee->rentedCar != "nil") {
                        cout << "You already have a car rented. Return it first before renting another.\n\n";
                        break;
                    }
                } else if (employee->record == "Good") {
                    // Allow a good employee to rent any number of cars
                } else if (employee->record == "Poor") {
                    // Disallow a poor employee from renting any car
                    cout << "Sorry, you are not eligible to rent a car due to poor record.\n\n";
                    break;
                }

                cout << "Enter the model of the car you want to rent: ";
                cin >> carModel;

                cout << "Enter the return date (day month year): ";
                returnDate = getUserInputDate();

                employeeDatabase.rentCar(employeeId, carModel, returnDate);
                carDB.rentCar(employee->name, employeeId, carModel, returnDate);
                break;
            }

            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    }

    return 0;
}

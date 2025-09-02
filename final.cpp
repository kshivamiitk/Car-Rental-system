#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>

using namespace std;
string tostring(int number) {
    ostringstream oss;
    oss << number;
    return oss.str();
}
class Date {
public:
    int day, month, year;

    Date() : day(0), month(0), year(0) {}

    Date(int d, int m, int y) : day(d), month(m), year(y) {}
    string getDateString() const {
        return tostring(day) + "/" + tostring(month) + "/" + tostring(year);
    }
    int calculateDifference(const Date& other) const {
        int days1 = day + month * 30 + year * 365;
        int days2 = other.day + other.month * 30 + other.year * 365;

        return days2 > days1?days2-days1:0;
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
            cout << "Rented by: " << renter << " until: "<<rentUntil.getDateString()<< endl;
        }
    }
};

class CarDatabase {
public:
    vector<Car> cars;
    void rentCar(const string& customerName, const string& customerId, const string& carModel, const Date& returnDate) {
    for (auto& car : cars) {
        if (car.model == carModel && car.isAvailable) {
            car.rent(customerName, returnDate);
            saveDatabase();
            cout << "Car rented successfully.\n\n";
            return;
        }
    }

    cout << "Car not found or not available for rent.\n\n";
}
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
    void deleteCustomer(const string& name, const string& id);
    void updateCustomer(const string& id, const string& newName, const string& newRecord);
    void searchCustomer(const string& id) const;
    Customer* getCustomerById(const string& id);
    void rentCar(const string& customerId, const string& carModel, const Date& returnDate) {
    for (auto& customer : customers) {
        if (customer.id == customerId) {
            customer.rentedCar = carModel;
            customer.rentUntil = returnDate;
            writeCustomersToFile(); // Save changes to the file
            cout << "Car rented successfully.\n\n";
            return;
        }
    }
    cout << "Customer not found in the database.\n\n";
}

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
    void viewRentedCar() const {
        if (rentedCar != "nil") {
            cout << "You are currently renting a car with model: " << rentedCar << endl;
            cout << "Return date: " << rentUntil.getDateString() << endl;
        } else {
            cout << "You are not currently renting any car.\n";
        }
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
    
    int option;
    CustomerDatabase customerDatabase;
   
    customerDatabase.readCustomersFromFile();

    EmployeeDatabase employeeDatabase;
    employeeDatabase.readEmployeesFromFile();
    CarDatabase carDB;
    carDB.loadDatabase();

    cout<<"*****************   welcome to the car rental system  ******************\n";
    cout<<endl;
    cout<<endl;
     cout<<"********* enter your positions(press 1 for manager , 2 for employee , 3 for customer 4 for knowing how this program works ****************\n";
    int position;
    cin>>position;
    if(position==1){//for the manager 
        cout<<"*********** welcome dear manager ************\n";
        int option2;
        do{
            cout<<"what do you want to do ?\n";
            cout<<"1.update|delete|add|search customer\n";
            cout<<"2.update|delete|add|search employee\n";
            cout<<"3.update|delete|add|search car\n";
            cout<<"4.see the list of the cars or add the cars \n";
            cout<<"5.exit\n";
            cout<<"enter your option\n";
            cin>>option2;
            if(option2==1){
                cout << "1. Delete a customer\n";
                cout << "2. Update a customer\n";
                cout << "3. Add a customer\n";
                cout << "4. search a customer\n";
                cout<<"choose option\n";
                int option3;
                cin>>option3;
                if(option3==1){
                    string name, id;
                cout << "Enter the name of the customer you want to delete: ";
                cin >> name;
                cout << "Enter the ID of the customer you want to delete: ";
                cin >> id;

                customerDatabase.deleteCustomer(name, id);
                cout<<"task done\n";
                }
                if(option3==2){
                    string id, newName, newRecord;
                cout << "Enter the ID of the customer you want to update: ";
                cin >> id;
                cout << "Enter the new name for the customer: ";
                cin >> newName;
                cout << "Enter the new record for the customer (Good/Average/Poor): ";
                cin >> newRecord;

                customerDatabase.updateCustomer(id, newName, newRecord);
                cout<<"task done\n";
                }
                if(option3==3){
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
                cout<<"task done\n";
                }
                if(option3==4){
                    string customerId;
    cout << "Enter the ID of the customer you want to search: ";
    cin >> customerId;

    customerDatabase.searchCustomer(customerId);
    cout<<"task done\n";
                }
            }
            if(option2==2){
                cout << "1. Delete an employee\n";
                cout << "2. Update an employee\n";
                cout << "3. Add an employee\n";
                cout<<"4. search an employee\n";
                cout<<"choose option\n";
                int option3;
                cin>>option3;
                
                if(option3==1){
                    string name, id;
                cout << "Enter the name of the employee you want to delete: ";
                cin >> name;
                cout << "Enter the ID of the employee you want to delete: ";
                cin >> id;

                employeeDatabase.deleteEmployee(name, id);
                cout<<"done";
                
                }
                if(option3==2){
                    string id, newName, newRecord;
                cout << "Enter the ID of the employee you want to update: ";
                cin >> id;
                cout << "Enter the new name for the employee: ";
                cin >> newName;
                cout << "Enter the new record for the employee (Good/Average/Poor): ";
                cin >> newRecord;

                employeeDatabase.updateEmployee(id, newName, newRecord);
                cout<<"task done\n";
                }
                if(option3==3){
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
                cout<<"done";
                }
                if(option3==4){
                    string employeeId;
    cout << "Enter the ID of the employee you want to search: ";
    cin >> employeeId;

    employeeDatabase.searchEmployee(employeeId);
    cout<<"done";
                }

            }
            if(option2==3){
                cout << "1. Delete a car\n";
                cout << "2. Update a car\n";
                cout << "3. Add a car\n";
                cout << "4. search a car\n";
                //cout<<"5.return a car\n";
                cout<<"choose option\n";
                int option3;
                cin>>option3;
                if(option3==1){
                    carDB.printCarList();
                    string model;
                cout << "Enter the model of the car you want to delete: ";
                cin >> model;

                carDB.deleteCar(model);
                cout << "Car deleted successfully!\n";
                carDB.saveDatabase();
                cout<<"done";
                
                }
                if(option3==2){
                    carDB.printCarList();
                        string model, newCondition;
                cout << "Enter the model of the car you want to update: ";
                cin >> model;
                cout << "Enter the new condition of the car: ";
                cin >> newCondition;

                carDB.updateCar(model, newCondition);
                cout << "Car updated successfully!\n";
                carDB.saveDatabase();
                cout<<"done";
                }
                if(option3==3){
                    string model, condition;
                cout << "Enter the model of the car: ";
                cin >> model;
                cout << "Enter the condition of the car: ";
                cin >> condition;

                carDB.addCar(model, condition);
                cout << "Car added successfully!\n";
                carDB.saveDatabase();
                cout<<"done";
                //break;
                }
                if(option3==4){
                string model;
                carDB.printCarList();
                cout << "Enter the model of the car you want to search: ";
                cin >> model;

                carDB.searchCar(model);
                cout<<"done";
                }
                
            }
            if(option2==4){
                cout<<"1.want to see the list\n";
                cout<<"2.add car\n";
                cout<<"choose option\n";
                int option3;
                cin>>option3;
                if(option3==1){
                    carDB.printCarList();
                }
                if(option3==2){
                    string model, condition;
                cout << "Enter the model of the car: ";
                cin >> model;
                cout << "Enter the condition of the car: ";
                cin >> condition;

                carDB.addCar(model, condition);
                cout << "Car added successfully!\n";
                carDB.saveDatabase();
                cout<<"done";
                }
                
                
            }
        }while(option2!=5);
    }








    if(position==2){//for the employee
       int option1;
       string name, id, password;
       bool isLoggedIn = false;
    Employee* employee = nullptr;

do {
    cout << "*********** welcome dear employee ************\n";
    

    cout << "Options:\n";
    if (!isLoggedIn) {
            cout << "1. Log in\n";
            cout << "2. Register as a new employee\n";
            cout << "3. Exit\n";
        } else {
            cout << "Logged in as: " << employee->name << " (ID: " << employee->id << ")\n";
            cout << "4. See the fine(first enter day today , then press enter , then enter month (like 01/02) , then press enter and then enter year(yyyy) )\n";
            cout << "5. rent a car(you will be displayed the list of cars)\n";
            cout << "6. view the rented car\n";
            cout << "7. return a car\n";
            cout << "8. log out \n";
            
        }

    cout << "Tell option: ";
    cin >> option1;

    switch (option1) {

    case 2: {
        
        cout << "Enter your name: ";
        cin >> name;
        cout << "Enter your ID: ";
        cin >> id;
        cout << "Enter your password: ";
        cin >> password;
        isLoggedIn=true;
        Employee newEmployee(name, id, password);
        employeeDatabase.addEmployee(newEmployee);
        //break;
    }
    case 1: {
        cout<<"log your credentials\n";
        cout<<"Enter you name: ";
        cin>>name;
        cout << "Enter your ID: ";
        cin >> id;
        cout << "Enter your password: ";
        cin >> password;

        employee = employeeDatabase.getEmployeeById(id);
        if (employee != nullptr) {
            if(employee->password!=password||employee->name!=name){
            cout<<"wrong password or username , please try again\n";
            break;
            
        }
            cout << "Employee found. Implement employee actions here...\n\n";
            isLoggedIn = true;
            break;
        }
        else {
            cout << "Employee not found. Please sign up.\n\n";
            break;
        }
        break;
    }
    case 3: {
        
        return 0;
    }
    case 4: {
        
        
        employee = employeeDatabase.getEmployeeById(id);
        if (employee != nullptr) {
           // Date currentDate = getUserInputDate();
            if(employee->rentedCar=="nil"){
                cout<<"you don't own a car , so no fine\n";
                break;
            }
            Date currentDate = getUserInputDate();
            double fine = employee->calculateFine(currentDate);
            cout << "Fine for " << employee->name << " (ID: " << employee->id << ") is Rs. " << fine << "\n\n";
        } else {
            cout << "Employee not found. Please sign up.\n\n";
        }
        break;
    }
    case 5: {
        // Rental logic for employee
    

     employee = employeeDatabase.getEmployeeById(id);
    if(employee->record=="Poor"){
        cout<<"you are not allowed any car because of poor record\n";
        break;
    }
    if(employee->rentedCar!="nil"){
        cout<<"you already own a car , please return to renew\n";
        break;
    }
    if (employee == nullptr) {
        cout << "Employee not found in the database.\n\n";
        break;
    }

    carDB.printCarList();

    // Assuming the rental logic for an employee is similar to that of a customer
    string model;
    cout << "Enter the model of the car you want to rent: ";
    cin >> model;

    bool carFound = false;
    for (size_t i = 0; i < carDB.cars.size(); ++i) {
        if (carDB.cars[i].model == model && carDB.cars[i].isAvailable) {
            carFound = true;
            string renterName;
            renterName = name;

            int date, month, year;
            cout << "Enter the return date (date month year)(first enter day (dd) then press enter and enter month (mm) and then enter year(yyyyy) all integers): ";
            cout << "Enter the day: ";
            cin >> date;
            cout << "Enter the month: ";
            cin >> month;
            cout << "Enter the year: ";
            cin >> year;

            Date rentUntilDate(date, month, year);
            carDB.cars[i].renter=renterName;
            carDB.cars[i].rentUntil = rentUntilDate;
            carDB.cars[i].rent(renterName, rentUntilDate);
            carDB.cars[i].rentUntil.day = date;
            carDB.cars[i].rentUntil.month = month;
            carDB.cars[i].rentUntil.year = year;
            employeeDatabase.rentCar(id, model, rentUntilDate);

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
    case 6: {
    string employeeId;
    employeeId=id;

    employee = employeeDatabase.getEmployeeById(employeeId);
    if (employee != nullptr) {
        employee->viewRentedCar();
    } else {
        cout << "Employee not found. Please sign up.\n\n";
    }
    break;
    }
    case 7: {
        // Return logic for employee
    string employeeId;
    employeeId = id;

    Employee* employee = employeeDatabase.getEmployeeById(employeeId);

    if (employee != nullptr ) {
        
        employee->viewRentedCar();
        if(employee->rentedCar == "nil")break;
        string model;
        cout << "Enter the model of the car you want to return: ";
        cin >> model;

        bool carFound = false;
        size_t rentedCarIndex = 0;

        for (size_t i = 0; i < carDB.cars.size(); ++i) {
            if (carDB.cars[i].model == model && !carDB.cars[i].isAvailable) {
                carFound = true;
                rentedCarIndex = i;
                break;
            }
        }

        if (carFound) {
            if (employee->rentedCar == model) {
                cout << "Car returned successfully!\n";
                carDB.cars[rentedCarIndex].isAvailable = true;
                carDB.cars[rentedCarIndex].renter = "";
                carDB.cars[rentedCarIndex].rentUntil = Date(0, 0, 0);

                employee->rentedCar = "nil";
                employee->rentUntil.day = 0;
                employee->rentUntil.month = 0;
                employee->rentUntil.year = 0;

                carDB.saveDatabase();
            } else {
                cout << "Error: You can only return the car you rented.\n";
            }
        } else {
            cout << "Car not found or not rented.\n";
        }
    } else {
        cout << "Employee not found. Please sign up.\n\n";
    }

    break;
    }
    case 8: {
        return 0;
        break;
    }

    default:
        break;
    }

} while (option1 != 3||option1!= 8);


    }
    if(position ==3){//for the customer
        
        
        int option1;
string name, id, password;
bool isLoggedIn = false;
Customer* customer = nullptr;

do {
    cout << "*********** welcome dear customer ************\n";

    cout << "Options:\n";
    if (!isLoggedIn) {
        cout << "1. Log in\n";
        cout << "2. Register as a new customer\n";
        cout << "3. Exit\n";
    } else {
        cout << "Logged in as: " << customer->name << " (ID: " << customer->id << ")\n";
        cout << "4. See the fine (enter the day today)\n";
        cout << "5. Rent a car (you will be displayed the list of cars)\n";
        cout << "6. View the rented car\n";
        cout << "7. Return a car\n";
        cout << "8. Log out\n";
    }

    cout << "Tell option: ";
    cin >> option1;

    switch (option1) {

    case 2: {

        cout << "Enter your name: ";
        cin >> name;
        cout << "Enter your ID: ";
        cin >> id;
        cout << "Enter your password: ";
        cin >> password;
        isLoggedIn = true;
        Customer newCustomer(name, id, password);
        customerDatabase.addCustomer(newCustomer);
        //break;
    }
    case 1: {
        cout<<"logged in\n";
        cout << "Enter your name: ";
        cin >> name;
        cout << "Enter your ID: ";
        cin >> id;
        cout << "Enter your password: ";
        cin >> password;

        customer = customerDatabase.getCustomerById(id);
        if (customer != nullptr) {
            if(customer->name!=name||customer->password!=password){
            cout<<"please check your user id and password\n";
            break;
            }
            cout << "Customer found. Implement customer actions here...\n\n";
            isLoggedIn = true;
        } 
        else {
            cout << "Customer not found. Please sign up.\n\n";
        }
        break;
    }
    case 3: {
        return 0;
    }
    case 4: {

        customer = customerDatabase.getCustomerById(id);
        if (customer != nullptr) {
            if(customer->rentedCar=="nil"){
                cout<<"you dont own a car, so no fine\n";
                break;
            }
            Date currentDate = getUserInputDate();
            double fine = customer->calculateFine(currentDate);
            cout << "Fine for " << customer->name << " (ID: " << customer->id << ") is Rs. " << fine << "\n\n";
        } else {
            cout << "Customer not found. Please sign up.\n\n";
        }
        break;
    }
    case 5: {
        // Rental logic for customer

        customer = customerDatabase.getCustomerById(id);

        if (customer == nullptr) {
            cout << "Customer not found in the database.\n\n";
            break;
        }
        if(customer->record=="Poor"){
            cout<<"you will not be given car because of bad record\n";
            break;
        }
        if(customer->rentedCar!="nil"){
            cout<<"you already own a car\n";
            break;
        }

        carDB.printCarList();

        // Assuming the rental logic for a customer is similar to that of an employee
        string model;
        cout << "Enter the model of the car you want to rent: ";
        cin >> model;
        
        if(customer->rentedCar!="nil"){
            cout<<"you already own a car\n";
        }
        bool carFound = false;
        for (size_t i = 0; i < carDB.cars.size(); ++i) {
            if (carDB.cars[i].model == model && carDB.cars[i].isAvailable) {
                carFound = true;
                string renterName;
                renterName = name;

                int date, month, year;
                cout << "Enter the return date (date month year)(first enter day (dd) then press enter and enter month (mm) and then enter year(yyyyy) all integers): ";
                cout << "Enter the day: ";
                cin >> date;
                cout << "Enter the month: ";
                cin >> month;
                cout << "Enter the year: ";
                cin >> year;

                Date rentUntilDate(date, month, year);
                carDB.cars[i].renter = renterName;
                carDB.cars[i].rentUntil = rentUntilDate;
                carDB.cars[i].rent(renterName, rentUntilDate);
                carDB.cars[i].rentUntil.day = date;
                carDB.cars[i].rentUntil.month = month;
                carDB.cars[i].rentUntil.year = year;
                customerDatabase.rentCar(id, model, rentUntilDate);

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
    case 6: {
        string customerId;
        customerId = id;

        customer = customerDatabase.getCustomerById(customerId);
        if (customer != nullptr) {
            customer->viewRentedCar();
        } else {
            cout << "Customer not found. Please sign up.\n\n";
        }
        break;
    }
    case 7: {
        // Return logic for customer
        string customerId;
        customerId = id;

        Customer* customer = customerDatabase.getCustomerById(customerId);

        if (customer != nullptr) {
            
            customer->viewRentedCar();
            string model;
            cout << "Enter the model of the car you want to return: ";
            cin >> model;

            bool carFound = false;
            size_t rentedCarIndex = 0;

            for (size_t i = 0; i < carDB.cars.size(); ++i) {
                if (carDB.cars[i].model == model && !carDB.cars[i].isAvailable) {
                    carFound = true;
                    rentedCarIndex = i;
                    break;
                }
            }

            if (carFound) {
                if (customer->rentedCar == model) {
                    cout << "Car returned successfully!\n";
                    carDB.cars[rentedCarIndex].isAvailable = true;
                    carDB.cars[rentedCarIndex].renter = "";
                    carDB.cars[rentedCarIndex].rentUntil = Date(0, 0, 0);

                    customer->rentedCar = "nil";
                    customer->rentUntil.day = 0;
                    customer->rentUntil.month = 0;
                    customer->rentUntil.year = 0;

                    carDB.saveDatabase();
                } else {
                    cout << "Error: You can only return the car you rented.\n";
                }
            } else {
                cout << "Car not found or not rented.\n";
            }
        } else {
            cout << "Customer not found. Please sign up.\n\n";
        }

        break;
    }
    case 8: {
        return 0;
        break;
    }

    default:
        break;
    }

} while (option1 != 3 || option1 != 8);

    }
   if(position==4){
    cout<<"These are the user guides for the first users , please read the following to know what this program can do \n";
    cout<<"The inputs here are highly script sensitive , ""shivam"" and ""Shivam"" are different \n also you are not allowed to leave spaces like ""kumar shivam"", instead please use ""kumar_shivam"""<<endl;
    cout<<"working of a manager:-\n there is no need of login for manager , just press 1 for it , you will be able to do the following tasks \n  you will be able to\n update(you can change name , and record of customer or employee) \n delete(you can delete any customer or employee)\n search(you can search any customer or employee)\n add(you can add any employee)\n ";
    cout<<"you can edit the car details similar to customers and employees \n also you can see the list of cars ";
    cout<<"for employee as well as customer :-\n you can rent a car(based on your record , if you have a good/average record you can rent one car else you are not allowed any car) \n you can view your rented car \n you can return your car \n you can see your current fine by putting down your date(that has to be given properly and fine per day will come out to be 100 rupees)\n\n\n\n ";
   }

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
void EmployeeDatabase::readEmployeesFromFile() {
    ifstream file("employee_database.csv");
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

            Employee employee(name, id, password);

            try {
                // Convert fineDue to double
                employee.fineDue = stod(fineDue);
            } catch (const invalid_argument& e) {
                cerr << "Error converting fineDue to double: " << e.what() << endl;
                continue;  // Skip this employee if conversion fails
            }

            employee.rentedCar = rentedCar;

            if (rentUntil != "nil") {
                istringstream dateStream(rentUntil);
                int day, month, year;
                dateStream >> day >> month >> year;
                employee.rentUntil = Date(day, month, year);
            }

            employee.record = record;

            employees.push_back(employee);
        }
        file.close();
    }
}

void EmployeeDatabase::writeEmployeesToFile() const {
    ofstream file("employee_database.csv");
    if (file.is_open()) {
        for (const auto& employee : employees) {
            file << employee.name << ',' << employee.id << ',' << employee.password << ','
                 << employee.fineDue << ',' << employee.rentedCar << ',';
            if (employee.rentUntil.day == 0) {
                file << "nil";
            } else {
                file << employee.rentUntil.day << ' ' << employee.rentUntil.month << ' ' << employee.rentUntil.year;
            }
            file << ',' << employee.record << '\n';
        }
        file.close();
    }
}

void EmployeeDatabase::addEmployee(const Employee& employee) {
    employees.push_back(employee);
    cout << "Employee added successfully.\n\n";
    writeEmployeesToFile();
}

void EmployeeDatabase::deleteEmployee(const string& name, const string& id) {
    auto it = remove_if(employees.begin(), employees.end(), EmployeeIdComparator(name, id));
    employees.erase(it, employees.end());
    writeEmployeesToFile();
}

void EmployeeDatabase::updateEmployee(const string& id, const string& newName, const string& newRecord) {
    for (auto& employee : employees) {
        if (employee.id == id) {
            employee.name = newName;
            employee.record = newRecord;
            cout << "Employee updated successfully.\n\n";
            writeEmployeesToFile();
            return;
        }
    }

    cout << "Employee not found in the database.\n\n";
}

void EmployeeDatabase::searchEmployee(const string& id) const {
    for (const auto& employee : employees) {
        if (employee.id == id) {
            cout << "Name: " << employee.name << ", ID: " << employee.id << ", Record: " << employee.record << endl;
            return;
        }
    }

    cout << "Employee not found in the database.\n\n";
}

Employee* EmployeeDatabase::getEmployeeById(const string& id) {
    for (auto& employee : employees) {
        if (employee.id == id) {
            return &employee;
        }
    }

    return nullptr;
}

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
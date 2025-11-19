#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Global Variable (Task 3)
string companyName = "AutoTech Ltd";


// Base Class (Task 1)
class Vehicle {
protected:
    string brand;
    string model;

public:
    static int count;

    Vehicle(string b, string m) {
        brand = b;
        model = m;
        count++;
    }

    // Getter methods for file writing
    string getBrand() { return brand; }
    string getModel() { return model; }

    virtual void displayInfo() {
        cout << "Brand: " << brand << ", Model: " << model << endl;
    }

    // Task 4: updateModel()
    void updateModel() {
        string newModel;  // local variable
        cout << "Enter new model for " << brand << ": ";
        cin >> newModel;
        model = newModel;  // update instance variable
    }

    virtual ~Vehicle() {}
};

// Initialize static variable
int Vehicle::count = 0;


// Derived Class: Car (Task 2)
class Car : public Vehicle {
    int seats;

public:
    Car(string b, string m, int s) : Vehicle(b, m) {
        if (s < 0)
            throw invalid_argument("Error: Seat count cannot be negative.");
        seats = s;
    }

    int getSeats() { return seats; }

    void displayInfo() override {
        cout << "Car → Brand: " << brand
             << ", Model: " << model
             << ", Seats: " << seats << endl;
    }
};


// Derived Class: Motorbike (Task 2)
class Motorbike : public Vehicle {
    int engineCapacity;

public:
    Motorbike(string b, string m, int e) : Vehicle(b, m) {
        if (e < 0)
            throw invalid_argument("Error: Engine capacity cannot be negative.");
        engineCapacity = e;
    }

    int getEngineCapacity() { return engineCapacity; }

    void displayInfo() override {
        cout << "Motorbike → Brand: " << brand
             << ", Model: " << model
             << ", Engine Capacity: " << engineCapacity << "cc"
             << endl;
    }
};


// MAIN PROGRAM (Tasks 3, 5, 6, 7)
int main() {
    cout << "Company: " << companyName << endl << endl;

    Vehicle* vehicles[4];
    int index = 0;

    // Exception Handling (Task 6)
    try {
        vehicles[index++] = new Car("Toyota", "Corolla", 5);
        vehicles[index++] = new Car("Honda", "Civic", 4);

        vehicles[index++] = new Motorbike("Yamaha", "R1", 1000);
        vehicles[index++] = new Motorbike("Suzuki", "GSX", 750);

    } catch (exception &ex) {
        cout << ex.what() << endl;
        return 1;
    }

    cout << "\nTotal Vehicles Created: " << Vehicle::count << endl << endl;

    // Polymorphism (Task 3)
    cout << "Displaying Vehicle Information:\n";
    for (int i = 0; i < 4; i++) {
        vehicles[i]->displayInfo();
    }

    // File Handling (Task 5)
    ofstream fout("vehicles.txt");
    if (fout) {
        for (int i = 0; i < 4; i++) {

            fout << "Vehicle " << (i + 1) << endl;
            fout << "Brand: " << vehicles[i]->getBrand() << endl;
            fout << "Model: " << vehicles[i]->getModel() << endl;

            // Identify type using dynamic_cast
            if (Car* c = dynamic_cast<Car*>(vehicles[i])) {
                fout << "Seats: " << c->getSeats() << endl;
            }
            else if (Motorbike* m = dynamic_cast<Motorbike*>(vehicles[i])) {
                fout << "Engine Capacity: " << m->getEngineCapacity() << "cc" << endl;
            }

            fout << "------------------------\n";
        }
        fout.close();
    }

    // Read from file
    cout << "\nReading from vehicles.txt:\n";
    ifstream fin("vehicles.txt");
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
    fin.close();

    // Free memory
    for (int i = 0; i < 4; i++) {
        delete vehicles[i];
    }

    return 0;
}

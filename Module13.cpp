#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <utility>

const size_t SERVICE_LIMIT = 5;

class Car {
protected:
    std::string name;
    bool isRepaired;

public:
    Car(const std::string& n) : name(n), isRepaired(false) {}
    virtual ~Car() = default;

    void Repair() {
        isRepaired = true;
        std::cout << "  [Repairing] " << name << " is now repaired." << std::endl;
    }

    const std::string& getName() const { return name; }
    bool getIsRepaired() const { return isRepaired; }

    virtual void print(std::ostream& os) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Car& car) {
    car.print(os);
    return os;
}

class PassengerCar : public Car {
public:
    PassengerCar(const std::string& n) : Car(n) {}

    void print(std::ostream& os) const override {
        os << "[PassengerCar] Name: " << name << ", Status: " << (isRepaired ? "Repaired" : "Needs Repair");
    }
};

class CargoCar : public Car {
public:
    CargoCar(const std::string& n) : Car(n) {}

    void print(std::ostream& os) const override {
        os << "[CargoCar] Name: " << name << ", Status: " << (isRepaired ? "Repaired" : "Needs Repair");
    }
};

template <typename T>
class Garage {
private:
    std::vector<std::unique_ptr<T>> repaired_cars;

public:
    void AddToGarage(std::unique_ptr<T> car) {
        if (car && car->getIsRepaired()) {
            std::cout << "  [Garage] Adding " << car->getName() << " to the garage." << std::endl;
            repaired_cars.push_back(std::move(car));
        }
        else {
            std::cout << "  [Garage] ERROR: Attempted to add non-repaired car." << std::endl;
        }
    }

    void DisplayAll() const {
        if (repaired_cars.empty()) {
            std::cout << "    Garage is empty." << std::endl;
            return;
        }
        for (const auto& car_ptr : repaired_cars) {
            std::cout << "    " << *car_ptr << std::endl;
        }
    }
};

template <typename T>
class ServiceStation {
private:
    std::string name;
    std::vector<std::unique_ptr<T>> queue;
    Garage<T> garage;

public:
    ServiceStation(const std::string& n) : name(n) {
        std::cout << "Service Station " << name << " created with limit " << SERVICE_LIMIT << "." << std::endl;
    }

    void AddCar(std::unique_ptr<T> car) {
        if (queue.size() < SERVICE_LIMIT) {
            std::cout << "[STO] Adding " << car->getName() << " to the queue." << std::endl;
            queue.push_back(std::move(car));
        }
        else {
            std::cerr << "[STO] ERROR: Cannot add " << car->getName() << ". Limit of " << SERVICE_LIMIT << " cars exceeded!" << std::endl;
        }
    }

    void RepairAll() {
        std::cout << "\n--- Repairing all cars at " << name << " ---" << std::endl;

        for (auto& car_ptr : queue) {
            car_ptr->Repair();
        }

        for (auto& car_ptr : queue) {
            garage.AddToGarage(std::move(car_ptr));
        }

        queue.clear();
        std::cout << "All repaired cars moved to the garage. STO queue is clear." << std::endl;
    }

    void DisplayGarage() const {
        std::cout << "\n--- " << name << " Garage Contents ---" << std::endl;
        garage.DisplayAll();
    }

    void DisplayQueue() const {
        std::cout << "\n--- " << name << " Current Queue (" << queue.size() << " cars) ---" << std::endl;
        if (queue.empty()) {
            std::cout << "    Queue is empty." << std::endl;
            return;
        }
        for (const auto& car_ptr : queue) {
            std::cout << "    " << *car_ptr << std::endl;
        }
    }
};

int main() {
    ServiceStation<PassengerCar> passenger_sto("Passenger-Service");
    ServiceStation<CargoCar> cargo_sto("Cargo-Service");

    
    std::cout << "             ADDING CARS (LIMIT 5)           " << std::endl;
    
    for (int i = 1; i <= 6; ++i) {
        passenger_sto.AddCar(std::make_unique<PassengerCar>("P-Car-" + std::to_string(i)));
    }

    for (int i = 1; i <= 6; ++i) {
        cargo_sto.AddCar(std::make_unique<CargoCar>("C-Car-" + std::to_string(i)));
    }

    passenger_sto.DisplayQueue();
    cargo_sto.DisplayQueue();

    passenger_sto.RepairAll();
    cargo_sto.RepairAll();

    passenger_sto.DisplayGarage();
    cargo_sto.DisplayGarage();

    passenger_sto.DisplayQueue();
    cargo_sto.DisplayQueue();

    return 0;
}
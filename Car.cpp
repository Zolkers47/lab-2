#include "Car.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <cstdlib>
#include <ctime>
#include <algorithm>

namespace aa{

    Car::Car() : brand(""), model(""), state_number(""), items() {
        std::cout << "Default constructor: Car object created" << std::endl;
    }

    Car::Car(const Car& other)
        : brand(other.brand), model(other.model), state_number(other.state_number), items(other.items) {
        std::cout << "Copy constructor: Car object copied (" << brand << " " << model << ")" << std::endl;
    }

    Car::Car(const std::string& br, const std::string& mod, const std::string& state, const std::vector<std::string>& it)
        : brand(br), model(mod), items(it) {
        if (isValidStateNumber(state)) {
            state_number = state;
        } else {
            state_number = "";
            std::cout << "ERROR: Invalid license plate number format!" << std::endl;
        }
        std::cout << "Full constructor: Car object created (" << brand << " " << model << ")" << std::endl;
    }

    Car::~Car() {
        items.clear();
        std::cout << "DESTRUCTOR: Car object deleted (" << brand << " " << model << ")" << std::endl;
    }

    Car& Car::operator=(const Car& other) {
        if (this != &other) {
            brand = other.brand;
            model = other.model;
            state_number = other.state_number;
            items = other.items;
            std::cout << "Assignment operator: Car object copied (" << brand << " " << model << ")" << std::endl;
        }
        return *this;
    }

    std::string Car::getBrand() const { return brand; }
    std::string Car::getModel() const { return model; }
    std::string Car::getStateNumber() const { return state_number; }
    std::vector<std::string> Car::getItems() const { return items; }

    bool Car::setStateNumber(const std::string& state) {
        if (isValidStateNumber(state)) {
            state_number = state;
            std::cout << "License plate number set: " << state << std::endl;
            return true;
        } else {
            std::cout << "ERROR: Invalid license plate number format! Expected format: А555АА" << std::endl;
            return false;
        }
    }

    bool Car::isValidStateNumber(const std::string& state) {
        std::regex pattern("^[А-Я]\\d{3}[А-Я]{2}$");
        return std::regex_match(state, pattern);
    }

    std::string Car::generateRandomStateNumber() {
        const char letters[] = "АВЕКМНОРСТУХ";
        const int num_letters = sizeof(letters) - 1;
        std::string result;
        result += letters[rand() % num_letters];
        for (int i = 0; i < 3; ++i) {
            result += '0' + rand() % 10;
        }
        result += letters[rand() % num_letters];
        result += letters[rand() % num_letters];
        return result;
    }

    Car Car::operator+(const Car& other) const {
        std::string newBrand = brand;
        std::string newModel = model;
        std::string newState;
        do {
            newState = generateRandomStateNumber();
        } while (newState == state_number || newState == other.state_number);

        std::vector<std::string> newItems = items;
        for (const auto& item : other.items) {
            if (find(newItems.begin(), newItems.end(), item) == newItems.end()) {
                newItems.push_back(item);
            }
        }
        return Car(newBrand, newModel, newState, newItems);
    }

    Car Car::operator-(const Car& other) const {
        std::string newBrand = brand;
        std::string newModel = model;
        std::string newState;
        do {
            newState = generateRandomStateNumber();
        } while (newState == state_number || newState == other.state_number);

        std::vector<std::string> newItems;
        for (const auto& item : items) {
            if (find(other.items.begin(), other.items.end(), item) == other.items.end()) {
                newItems.push_back(item);
            }
        }
        for (const auto& item : other.items) {
            if (find(items.begin(), items.end(), item) == items.end()) {
                newItems.push_back(item);
            }
        }
        return Car(newBrand, newModel, newState, newItems);
    }

    Car Car::operator/(const Car& other) const {
        std::string newBrand = other.brand;
        std::string newModel = other.model;
        std::string newState;
        do {
            newState = generateRandomStateNumber();
        } while (newState == state_number || newState == other.state_number);

        std::vector<std::string> newItems;
        for (const auto& item : items) {
            if (find(other.items.begin(), other.items.end(), item) != other.items.end()) {
                newItems.push_back(item);
            }
        }
        return Car(newBrand, newModel, newState, newItems);
    }

    void Car::displayInfo() const {
        std::cout << "\n========== CAR INFORMATION ==========" << std::endl;
        std::cout << "Brand:           " << brand << std::endl;
        std::cout << "Model:           " << model << std::endl;
        std::cout << "License plate:   " << state_number << std::endl;
        std::cout << "Items in trunk:  ";
        if (items.empty()) {
            std::cout << "empty";
        } else {
            for (size_t i = 0; i < items.size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << items[i];
            }
        }
        std::cout << std::endl;
        std::cout << "=====================================" << std::endl;
    }
}
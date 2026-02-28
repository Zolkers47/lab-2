#pragma once
#include <string>
#include <vector>
namespace aa{
    class Car{
        private:
            std::string brand;
            std::string model;
            std::string state_number;
            std::vector<std::string> items;
        public:
            Car();
            Car(const Car& other);
            Car(const std::string& br, const std::string& mod, const std::string& state, const std::vector<std::string>& it);
            ~Car();
            Car& operator=(const Car& other);
            std::string getBrand() const;
            std::string getModel() const;
            std::string getStateNumber() const;
            std::vector<std::string> getItems() const;
            bool setStateNumber(const std::string& state);
            static bool isValidStateNumber(const std::string& state);
            static std::string generateRandomStateNumber();
            Car operator+(const Car& other) const;
            Car operator-(const Car& other) const;
            Car operator/(const Car& other) const;
            void displayInfo() const;

    };
}
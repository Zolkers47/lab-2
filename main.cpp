#include <iostream>
#include "Car.hpp"
#include <string>
#include <vector>
#include <windows.h>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1241);
    SetConsoleOutputCP(1241);
    srand(time(nullptr));

    vector<string> items1 = {"a", "b", "v"};
    vector<string> items2 = {"v", "t", "k"};

    aa::Car car1("A", "Model1", "А777АА", items1);
    aa::Car car2("B", "Model2", "В777ВВ", items2);

    cout << "Initial cars:" << endl;
    car1.displayInfo();
    car2.displayInfo();

    cout << "Operator + (union)" << endl;
    aa::Car sum = car1 + car2;
    sum.displayInfo();

    cout << "Operator - (symmetric difference)" << endl;
    aa::Car diff = car1 - car2;
    diff.displayInfo();

    cout << "Operator / (intersection)" << endl;
    aa::Car inter = car1 / car2;
    inter.displayInfo();

    cout << "Copy constructor" << endl;
    aa::Car car3 = car1;
    car3.displayInfo();

    cout << "Assignment operator" << endl;
    aa::Car car4;
    car4 = car2;
    car4.displayInfo();

    return 0;
}
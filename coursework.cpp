#include <iostream>
#include <math.h>
#include <string>
#include <clocale>
#include <fstream>
using namespace std;

long int n, n1, m, i, j;

struct date
{
    int day;
    int month;
    int year;
};

struct WORK
{
    string type_of_work;
    string unit_of_measurement;
    double cost_of_work;
};

struct FIRMA
{
    WORK task;
    long int number_of_account;
    string name_of_company;
    double amount_of_work;

};

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "ip";
    
    return 0;
}
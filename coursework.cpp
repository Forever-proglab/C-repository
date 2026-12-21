#include <iostream>
#include <math.h>
#include <string>
#include <clocale>
#include <fstream>
using namespace std;
fstream both;
ifstream infile;
ofstream outfile;
void Loadfromfile();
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
    int j;
    while (1)
    {
        cout << "Введите номер функции:"; cin >> j;
        switch (j)
        {
            case 1:
                cout << "ip\n";
                break;
    
            default:
                cout << "Пункта с номером " << j <<" нет\n";
                break;
        }    
    }

    return 0;
}
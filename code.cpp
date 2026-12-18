#include <iostream>
#include <math.h>
using namespace std;
int main(){    
    setlocale(LC_ALL, "Russian");
    long long int k=0, x;
    double S=1, eps, eps1, t=1;
    cout << "x="; cin>>x;
    cout << "eps начальное="; cin>>eps;
    cout << "eps конечное="; cin>>eps1;
    cout << "\n";
    if (eps <= 0 || eps1 <= 0){
        cout << "число epsilon должно быть положительным";
        return 0;
    }
    while (eps>=eps1)
    {       
        cout << t << "\n";
        k++;
        t=t*(-x)/(k*k);
        if (abs(t)<eps){
            k=0; 
            t=1;
            eps=eps/10;
            cout<< "\n";
            continue;
        }
        S+=t;
    }
    cout << "S="<< S<< "\n";

    return 0;
}
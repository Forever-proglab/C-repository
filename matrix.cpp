#include <iostream>
#include <math.h>
#include <string>
using namespace std;
int main() {
    setlocale(LC_ALL, "Russian");
    long long int n, i, j, k, h=1;

    cout << "Введите порядок матрицы: "; cin >> n;

    double d[n][n];              
    double b[n * n];             

    for (i=0; i<n; i++)
        for (j=0; j<n; j++){
            cout <<"Элемент "<<i+1<<" строки и "<<j+1<<" столбца матрицы равен "; cin>>d[i][j];
        }
    cout << "Матрица d: \n";
    for (i=0; i<n; i++){
        for (j=0; j<n; j++){
            cout << d[i][j]<<' ';
        }
        cout << "\n";
    }
    cout << "\n";
    k = 0;
    i = 0, j = n - 1;         
    b[k++] = d[i][j];
    for (int m = n - 1, h; m >= 1; m--, h++) {
        if ((n - 1 - m) % 2 == 0) {
            
            for (int s = 0; s < m; s++) { j--; b[k++] = d[i][j]; }
            
            for (int s = 0; s < m; s++) { i++; b[k++] = d[i][j]; }
            
            j++; b[k++] = d[i][j];
        } else {
            
            for (int s = 0; s < m; s++) { i--; b[k++] = d[i][j]; }
            
            for (int s = 0; s < m; s++) { j++; b[k++] = d[i][j]; }
            
            i++; b[k++] = d[i][j];
        }
        /*for (long int q=h; q<=(n-1); q++){
            for (long int p=h; p<=(n-1); p++){
                cout << d[q][p]<<' ';
            }
            cout << "\n";
        }
        cout << "\n";*/
    }
    //cout << d[n-1][n-1];

    cout << "\nМассив b:\n";
    for (long long int q = 0; q < n * n; q++)
        cout << b[q] << " ";

    return 0;
}
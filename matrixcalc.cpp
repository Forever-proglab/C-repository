#include <iostream>
#include <math.h>
#include <string>
using namespace std;
int main() {
    setlocale(LC_ALL, "Russian");
    long long int n, n1, m, i, j;

    cout << "Введите порядок матрицы A: "; cin >> m;
    cout << "n="; cin >> n;
    double A[m][m],C[m][m],B[m][m],D[m][m];             

    for (i=0; i<m; i++)
        for (j=0; j<m; j++){
            cout <<"Элемент "<<i+1<<" строки и "<<j+1<<" столбца матрицы A равен "; cin>>A[i][j];
        }
    cout << "Матрица A: \n";
    for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            cout << A[i][j]<<' ';
        }
        cout << "\n";
    }
    for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            A[i][j]=A[i][j]*(-1);
        }
        cout << "\n";
    }
    for ( n1=1; n1 <= n; n1++)
    {
        cout << n1<< endl;
    }
    
    return 0;
}
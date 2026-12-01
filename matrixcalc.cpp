#include <iostream>
#include <math.h>
#include <string>
using namespace std;
int main() {
    setlocale(LC_ALL, "Russian");
    long long int n, n1, m, i, j;

    cout << "Введите порядок матрицы A: "; cin >> m;
    cout << "n="; cin >> n;
    double A[m][m],C[m][m],B[m][m],A1[m][m];             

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
            A1[i][j]=A[i][j];
        }
    }
    for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            C[i][j]=(A[i][j]*(-1));
        }
    }
    for ( n1=2; n1 <= n; n1++)
    {
        for (i=0; i<m; i++){
            for (j=0; j<m; j++){
                long int c = 0;
                for (long int j1=0; j1<m; j1++){
                    c+=(A[i][j1]*A1[j1][j]);
                }
                B[i][j]=c;
            }
        }
        for (i=0; i<m; i++){
            for (j=0; j<m; j++){
                A[i][j]=B[i][j];
            }
        }
        cout << "Матрица A "<< n1 <<" степени:\n";
        for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            cout << A[i][j]<<' ';
        }
        cout << "\n";
    }
        for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            C[i][j]+=(A[i][j]*pow((-1),n1));
        }
    }
    }
    cout << "Матрица C: \n";
    for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            cout << C[i][j]<<' ';
        }
        cout << "\n";
    }
    
    return 0;
}
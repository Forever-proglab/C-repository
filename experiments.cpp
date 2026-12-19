#include <iostream>
#include <math.h>
#include <string>
#include <clocale>
using namespace std;
long int n, n1, m, i, j;
void inputArray(double (*a)[20], string S);
void printArray(double (*a)[20]);
void multiArrays(double (*A)[20], double (*A1)[20], double (*C)[20]);
void expArray(double (*a)[20], double (*a1)[20]);
void sumArrays(double (*A)[20], double (*B)[20], double (*C)[20]);
void addArray(double (*a)[20], double (*c)[20]);
void inputArray(double (*A)[20], string S) {
    for (i=0; i<m; i++)
        for (j=0; j<m; j++){
            cout <<"Элемент "<<i+1<<" строки и "<<j+1<<" столбца матрицы "<<S<<" равен "; cin>>A[i][j];
        }
}
void printArray(double (*a)[20]) {
    for (i = 0; i < m; ++i) {
        for (j = 0; j < m; ++j) {
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }
}
void multiArrays(double (*A)[20], double (*A1)[20], double (*C)[20]) {
    double b[20][20];
    for (i=0; i<m; i++){
            for (j=0; j<m; j++){
                long int c = 0;
                for (long int j1=0; j1<m; j1++){
                    c+=(A[i][j1]*A1[j1][j]);
                }
                b[i][j]=c;
            }
        }
        for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            C[i][j]=b[i][j];
        }
    }
}
void expArray(double (*a)[20], double (*a1)[20]) {
    double b[20][20];
    for (i=0; i<m; i++){
            for (j=0; j<m; j++){
                long int c = 0;
                for (long int j1=0; j1<m; j1++){
                    c+=(a[i][j1]*a1[j1][j]);
                }
                b[i][j]=c;
            }
        }
        for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            a[i][j]=b[i][j];
        }
    }
}
void sumArrays(double (*A)[20], double (*B)[20], double (*C)[20]) {
    for (i=0; i<m; i++){
            for (j=0; j<m; j++){
                    C[i][j]=(A[i][j]+B[i][j]);
            }
        }
}
void addArray(double (*a)[20], double (*c)[20]) {
    for (i=0; i<m; i++){
        for (j=0; j<m; j++){
            c[i][j]+=(a[i][j]*pow((-1),n1));
        }
    }
}
int main() {
    setlocale(LC_ALL, "Russian");
    double A[20][20],C[20][20],A1[20][20];    
    cout << "Введите порядок матрицы A: "; cin >> m;
    cout << "n="; cin >> n;
    inputArray(A, "A");
    cout << "Матрица A: \n";
    printArray(A);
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
        expArray(A, A1);
        cout << "Матрица A "<< n1 <<" степени:\n";
        printArray(A);
        addArray(A, C);
    }
    cout << "Матрица C: \n";
    printArray(C);
    
    return 0;
}
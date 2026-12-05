#include <iostream>
#include <math.h>
#include <string>
#include <clocale>
using namespace std;
void inputArray(double (*a)[20], long int rows) { // или void printArray(int a[][4], size_t rows);
    for (long int i=0; i<rows; i++)
        for (long int j=0; j<rows; j++){
            cout <<"Элемент "<<i+1<<" строки и "<<j+1<<" столбца матрицы A равен "; cin>>a[i][j];
        }
}
void printArray(double (*a)[20], long int rows) { // или void printArray(int a[][4], size_t rows)
    cout << "Матрица A: \n";
    for (long int i = 0; i < rows; ++i) {
        for (long int j = 0; j < rows; ++j) {
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }
}
void multiArrays(double (*a)[20],double (*b)[20], double (*c)[20], long int rows) { // или void printArray(int a[][4], size_t rows)
    cout << "Матрица A: \n";
    for (long int i = 0; i < rows; ++i) {
        for (long int j = 0; j < rows; ++j) {
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }
}
void printArray(double (*a)[20], long int rows) { // или void printArray(int a[][4], size_t rows)
    cout << "Матрица A: \n";
    for (long int i = 0; i < rows; ++i) {
        for (long int j = 0; j < rows; ++j) {
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }
}
void printArray(double (*a)[20], long int rows) { // или void printArray(int a[][4], size_t rows)
    cout << "Матрица A: \n";
    for (long int i = 0; i < rows; ++i) {
        for (long int j = 0; j < rows; ++j) {
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }
}
void printArray(double (*a)[20], long int rows) { // или void printArray(int a[][4], size_t rows)
    cout << "Матрица A: \n";
    for (long int i = 0; i < rows; ++i) {
        for (long int j = 0; j < rows; ++j) {
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }
}
int main() {
    setlocale(LC_ALL, "Russian");
    long int n, n1, m, i, j;
    double A[20][20],C[20][20],B[20][20],A1[20][20];    
    cout << "Введите порядок матрицы A: "; cin >> m;
    cout << "n="; cin >> n;
         
    inputArray(A, m);
    printArray(A, m);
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
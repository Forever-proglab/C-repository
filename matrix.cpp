#include <iostream>
#include <math.h>
#include <string>
using namespace std;
int main() {
    setlocale(LC_ALL, "Russian");
           // максимальный размер матрицы
    long long int n, i, j, k;

    cout << "Введите порядок матрицы: "; cin >> n;

    double d[n][n];              // исходная матрица
    double b[n * n];             // одномерный массив из N*N элементов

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

    // Формируем массив b в порядке с рисунка:
    // старт — правый верхний угол, далее движение "змейкой-спиралью".
    k = 0;
    i = 0, j = n - 1;           // индексы текущего элемента
    b[k++] = d[i][j];

    for (int m = n - 1; m >= 1; m--) {
        if ((n - 1 - m) % 2 == 0) {
            // 1) влево на m
            for (int s = 0; s < m; s++) { j--; b[k++] = d[i][j]; }
            // 2) вниз на m
            for (int s = 0; s < m; s++) { i++; b[k++] = d[i][j]; }
            // 3) вправо на 1
            j++; b[k++] = d[i][j];
        } else {
            // 1) вверх на m
            for (int s = 0; s < m; s++) { i--; b[k++] = d[i][j]; }
            // 2) вправо на m
            for (int s = 0; s < m; s++) { j++; b[k++] = d[i][j]; }
            // 3) вниз на 1
            i++; b[k++] = d[i][j];
        }
    }

    cout << "\nМассив b:\n";
    for (long long int q = 0; q < n * n; q++)
        cout << b[q] << " ";
    cout << endl;

    return 0;
}
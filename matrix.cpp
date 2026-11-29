#include <iostream>
#include <math.h>
#include <string>
using namespace std;
int main(){
    setlocale(LC_ALL, "Russian");
    double m=0;
    long long int N, i, j, n, i1=0, j1=0;

    cout << "N="; cin >> N;

    double a[N][N], b[(N*N)];

    for (i=0; i<N; i++)
        for (j=0; j<N; j++){
            cout <<"Элемент "<<i+1<<" строки и "<<j+1<<" столбца матрицы равен "; cin>>a[i][j];
        }
    cout << "Матрица a: \n";
    for (i=0; i<N; i++){
        for (j=0; j<N; j++){
            cout << a[i][j]<<' ';
        }
        cout << "\n";
    }


    do
    {
        for (i=0, j=N-1, n=0; j>=j1; n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j];
            if (j==j1) break;
            j--;
        }
        i++;
        n++; if (n>=(N*N)) break;
        for (i, n; (N-1)>=i; n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j];
            if (i==(N-1)) break;
            i++;
        }
        j++;
        n++; if (n>=(N*N)) break;
        b[n]=a[i][j]; 
        n++; if (n>=(N*N)) break;
        i1++; j1++;
        for (i, n; i1<=i; n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j];
            if (i==i1) break;
            i--;
        }
        n++; if (n>=(N*N)) break;
        for (j, n; j<=(N-1); n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j];
            if (j==(N-1)) break;
            j++;
        }
        n++; if (n>=(N*N)) break; i++;
        b[n]=a[i][j];
        n++;
    } while ((N*N)>n);
    cout << "Массив b:\n";
    for (n=0; n<(N*N); n++){
        cout << b[n]<<' ';
    }
    return 0;
}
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
        for (i=i1, j=N-1, n=0; j>=j1; j--, n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j];
        }
        j=j1; i1++;
        n++; if (n>=(N*N)) break;
        for (i=i1, n; (N-1)>=i; i++, n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j];
        }
        i--; i1=i; j1++; j=j1;
        n++; if (n>=(N*N)) break;
        b[n]=a[i][j1]; 
        n++; if (n>=(N*N)) break;
        for (i, n; i1<i; n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j1];
            i--;
        }
        n++; if (n>=(N*N)) break;
        for (j=j1, i++, n; j<N; n++){
            if (n>=(N*N)) break;
            b[n]=a[i][j];
            j++;
        }
        n++; if (n>=(N*N)) break; j--; i++;
        b[n]=a[i][j];
        n++;
    } while ((N*N)>n);
    cout << "Массив b:\n";
    for (n=0; n<(N*N); n++){
        cout << b[n]<<' ';
    }
    return 0;
}
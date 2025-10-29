#include <iostream>
#include <vector>
#include <omp.h>
#include <iomanip>  // for fixed and setprecision
#include<ctime>

using namespace std;

int main() {
int N;
cout << "Enter matrix Dimension: ";
cin >> N;


vector<vector<double>> A(N, vector<double>(N));
vector<vector<double>> B(N, vector<double>(N));
vector<vector<double>> C_sequential(N, vector<double>(N, 0.0));
vector<vector<double>> C_parallel(N, vector<double>(N, 0.0));

srand(time(0));
cout<<"matrix A : "<<endl;
for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
        A[i][j]=rand()%1000;
        cout<<A[i][j]<<" ";
    }
    cout<<endl;
}
cout<<"matrix B : "<<endl;
for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
        B[i][j]=rand()%1000;
        cout<<B[i][j]<<" ";
    }
    cout<<endl;
}

double start = omp_get_wtime(); //sequential
for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
        for (int k = 0; k < N; k++) {
            C_sequential[i][j] += A[i][k] * B[k][j];
        }
    }
}
double end = omp_get_wtime();
double serial_time = end - start;


start = omp_get_wtime(); // parallel
#pragma omp parallel for collapse(2)
for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
        for (int k = 0; k < N; k++) {
            C_parallel[i][j] += A[i][k] * B[k][j];
        }
    }
}
end = omp_get_wtime();
double parallel_time = end - start;
cout<<"result : "<<endl;
for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
        cout<<C_sequential[i][j]<<" ";
    }
    cout<<endl;
}

cout << fixed << setprecision(10); 
cout << "Serial Execution Time   : " << serial_time << " seconds\n";
cout << "Parallel Execution Time : " << parallel_time << " seconds\n";

return 0;
}

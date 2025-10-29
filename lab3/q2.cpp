#include<iostream>
#include<omp.h>
#include<iomanip>
using namespace std;

int main() {
    int N;
    cout << "Enter N: ";
    cin >> N;

    long long sum = 0;
    double start, end;

    cout<<fixed<<setprecision(6);

    start = omp_get_wtime();
    for (int i = 1; i <= N; i++) {
        sum += (long long)i * i;
    }
    end = omp_get_wtime();
    cout << "\nSerial Sum of squares = " << sum
         << " | Time = " << (end - start) << " s" << endl;

    omp_set_num_threads(5);

    sum = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum) schedule(static)
    for (int i = 1; i <= N; i++) {
        sum += (long long)i * i;
    }
    end = omp_get_wtime();
    cout << "Parallel - static Sum = " << sum
         << " | Time = " << (end - start) << " s" << endl;

    sum = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum) schedule(static, 5)
    for (int i = 1; i <= N; i++) {
        sum += (long long)i * i;
    }
    end = omp_get_wtime();
    cout << "Parallel - static,5 Sum = " << sum
         << " | Time = " << (end - start) << " s" << endl;

    sum = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum) schedule(dynamic)
    for (int i = 1; i <= N; i++) {
        sum += (long long)i * i;
    }
    end = omp_get_wtime();
    cout << "Parallel - dynamic Sum = " << sum
         << " | Time = " << (end - start) << " s" << endl;

    sum = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum) schedule(dynamic, 5)
    for (int i = 1; i <= N; i++) {
        sum += (long long)i * i;
    }
    end = omp_get_wtime();
    cout << "Parallel - dynamic,5 Sum = " << sum
         << " | Time = " << (end - start) << " s" << endl;

    
    sum = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum) schedule(guided)
    for (int i = 1; i <= N; i++) {
        sum += (long long)i * i;
    }
    end = omp_get_wtime();
    cout << "Parallel - guided Sum = " << sum
         << " | Time = " << (end - start) << " s" << endl;

    sum = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum) schedule(guided, 5)
    for (int i = 1; i <= N; i++) {
        sum += (long long)i * i;
    }
    end = omp_get_wtime();
    cout << "Parallel - guided,5 Sum = " << sum
         << " | Time = " << (end - start) << " s" << endl;

    return 0;
}

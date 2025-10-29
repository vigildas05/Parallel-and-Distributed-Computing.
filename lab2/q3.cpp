#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    double start, end;

    start = omp_get_wtime();
    for(int i = 0; i < 10; i++) {
        cout << "Welcome to IIIT Kottayam (Sequential)" << endl;
    }
    end = omp_get_wtime();
    cout << "Sequential Time = " << (end - start) << " s" << endl;

    start = omp_get_wtime();
    #pragma omp parallel for
    for(int i = 0; i < 10; i++) {
        cout << "Welcome to IIIT Kottayam (Parallel)" << endl;
    }
    end = omp_get_wtime();
    cout << "Parallel Time = " << (end - start) << " s" << endl;

    return 0;
}

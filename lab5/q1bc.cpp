#include <iostream>
#include <omp.h>
#include <cstdlib>   
#include <ctime>     
using namespace std;

void oddEvenSortSerial(int arr[], int n) {
    for (int phase = 0; phase < n; phase++) {
        if (phase % 2 == 0) {
            for (int i = 0; i < n - 1; i += 2) {
                if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
            }
        } else {
            for (int i = 1; i < n - 1; i += 2) {
                if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
            }
        }
    }
}

void oddEvenSortParallel(int arr[], int n, int P) {
    omp_set_num_threads(P);
    for (int phase = 0; phase < n; phase++) {
        if (phase % 2 == 0) {
            #pragma omp parallel for
            for (int i = 0; i < n - 1; i += 2) {
                if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
            }
        } else {
            #pragma omp parallel for
            for (int i = 1; i < n - 1; i += 2) {
                if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
            }
        }
    }
}

int main() {
    srand(time(0)); 

    int n, P;
    cout << "Enter number of elements: ";
    cin >> n;
    cout << "Enter number of threads: ";
    cin >> P;

    int *arr1 = new int[n];
    int *arr2 = new int[n];

    for (int i = 0; i < n; i++) {
        arr1[i] = rand() % 1000 + 1;
        arr2[i] = arr1[i];
    }

    cout << "Unsorted Array: ";
    for (int i = 0; i < n; i++) cout << arr1[i] << " ";
    cout << endl << endl;

    double start_serial = omp_get_wtime();
    oddEvenSortSerial(arr1, n);
    double end_serial = omp_get_wtime();

    cout << "Serial Odd-Even Sorted: ";
    for (int i = 0; i < n; i++) cout << arr1[i] << " ";
    cout << endl;
    cout << "Time taken (Serial): " << (end_serial - start_serial) << " seconds" << endl << endl;

    double start_parallel = omp_get_wtime();
    oddEvenSortParallel(arr2, n, P);
    double end_parallel = omp_get_wtime();

    cout << "Parallel Odd-Even Sorted: ";
    for (int i = 0; i < n; i++) cout << arr2[i] << " ";
    cout << endl;
    cout << "Time taken (Parallel with " << P << " threads): " 
         << (end_parallel - start_parallel) << " seconds" << endl;

    delete[] arr1;
    delete[] arr2;

    return 0;
}

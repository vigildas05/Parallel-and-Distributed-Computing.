#include <iostream>
#include <omp.h>
#include <cmath>
#include <vector>
#include<iomanip>
using namespace std;

// Serial Gaussian elimination + back substitution
void solveSerial(vector<vector<double>> A, vector<double> b,
                 vector<double> &x, double &time_taken) {
    int N = A.size();
    double start_time = omp_get_wtime();

    for (int k = 0; k < N - 1; k++) {
        int maxRow = k;
        for (int i = k + 1; i < N; i++) {
            if (fabs(A[i][k]) > fabs(A[maxRow][k])) maxRow = i;
        }
        for (int j = 0; j < N; j++) swap(A[k][j], A[maxRow][j]);
        swap(b[k], b[maxRow]);

        for (int i = k + 1; i < N; i++) {
            double factor = A[i][k] / A[k][k];
            for (int j = k; j < N; j++) {
                A[i][j] -= factor * A[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    x.assign(N, 0.0);
    for (int i = N - 1; i >= 0; i--) {
        double sum = b[i];
        for (int j = i + 1; j < N; j++) sum -= A[i][j] * x[j];
        x[i] = sum / A[i][i];
    }

    double end_time = omp_get_wtime();
    time_taken = end_time - start_time;
}

// Parallel Gaussian elimination + back substitution with thread info
void solveParallel(vector<vector<double>> A, vector<double> b,
                   vector<double> &x, double &time_taken) {
    int N = A.size();
    double start_time = omp_get_wtime();

    int nThreads = 0;

    for (int k = 0; k < N - 1; k++) {
        // Pivot (serial)
        int maxRow = k;
        for (int i = k + 1; i < N; i++) {
            if (fabs(A[i][k]) > fabs(A[maxRow][k])) maxRow = i;
        }
        for (int j = 0; j < N; j++) swap(A[k][j], A[maxRow][j]);
        swap(b[k], b[maxRow]);

        // Parallel elimination
        #pragma omp parallel for
        for (int i = k + 1; i < N; i++) {
            double factor = A[i][k] / A[k][k];
            for (int j = k; j < N; j++) {
                A[i][j] -= factor * A[k][j];
            }
            b[i] -= factor * b[k];
            int tid = omp_get_thread_num();
            if (tid==0) nThreads = omp_get_num_threads();
            printf("Thread %d updated row %d at step k=%d\n", tid, i, k);
        }
    }

    x.assign(N, 0.0);
    // Back substitution (still mostly sequential)
    for (int i = N - 1; i >= 0; i--) {
        double sum = b[i];
        // inner sum in parallel
        #pragma omp parallel for reduction(-:sum)
        for (int j = i + 1; j < N; j++) {
            sum -= A[i][j] * x[j];
        }
        x[i] = sum / A[i][i];
        // show which thread stores x[i] (will usually be thread 0)
        printf("Thread %d computed x[%d] = %f\n", omp_get_thread_num(), i, x[i]);
    }

    double end_time = omp_get_wtime();
    time_taken = end_time - start_time;
    cout << "\nNumber of threads actually used = " << nThreads << "\n";
}

int main() {
    // Hardcoded 3×3 example
    int N = 3;
    cout<<fixed<<setprecision(7);
    vector<vector<double>> A = {
        {1, -1, 1},
        {2, 3, -1},
        {3, -2,-9}
    };
    vector<double> b = {8, -2, 9};

    // Force 5 threads for parallel region
    omp_set_num_threads(5);

    vector<double> x_serial, x_parallel;
    double t_serial, t_parallel;

    // Solve serial
    solveSerial(A, b, x_serial, t_serial);
    // Solve parallel
    solveParallel(A, b, x_parallel, t_parallel);

    cout << "\nSerial solution:   [ ";
    for (double v : x_serial) cout << v << " ";
    cout << "]  time = " << t_serial << " s\n";

    cout << "Parallel solution: [ ";
    for (double v : x_parallel) cout << v << " ";
    cout << "]  time = " << t_parallel << " s\n";

    return 0;
}

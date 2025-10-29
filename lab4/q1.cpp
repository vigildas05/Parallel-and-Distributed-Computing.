#include <iostream>
#include <omp.h>
#include <cmath>
#include <iomanip>
using namespace std;

// Function f(x) = 4 / (1 + x^2)
double f(double x) {
    return 4.0 / (1.0 + x * x);
}

// Serial version
double compute_pi_serial(int n, int method) {
    double a = 0.0, b = 1.0;
    double width = (b - a) / n;
    double sum = 0.0;

    for (int i = 0; i < n; i++) {
        double x;
        if (method == 1) x = a + i * width;           // Left point
        else if (method == 2) x = a + (i + 1) * width; // Right point
        else x = a + (i + 0.5) * width;               // Midpoint
        sum += f(x);
    }
    return sum * width;
}

// Parallel with critical
double compute_pi_parallel_critical(int n, int method, int num_threads) {
    double a = 0.0, b = 1.0;
    double width = (b - a) / n;
    double sum = 0.0;

    #pragma omp parallel num_threads(num_threads)
    {
        double local_sum = 0.0;
        int tid = omp_get_thread_num();

        #pragma omp for
        for (int i = 0; i < n; i++) {
            double x;
            if (method == 1) x = a + i * width;
            else if (method == 2) x = a + (i + 1) * width;
            else x = a + (i + 0.5) * width;
            local_sum += f(x);
        }

        double area = local_sum * width;
        #pragma omp critical
        {
            sum += local_sum;
            cout << "Thread " << tid << " (critical) partial area = " << area << endl;
        }
    }
    return sum * width;
}

// Parallel with atomic
double compute_pi_parallel_atomic(int n, int method, int num_threads) {
    double a = 0.0, b = 1.0;
    double width = (b - a) / n;
    double sum = 0.0;

    #pragma omp parallel num_threads(num_threads)
    {
        double local_sum = 0.0;
        int tid = omp_get_thread_num();

        #pragma omp for
        for (int i = 0; i < n; i++) {
            double x;
            if (method == 1) x = a + i * width;
            else if (method == 2) x = a + (i + 1) * width;
            else x = a + (i + 0.5) * width;
            local_sum += f(x);
        }

        double area = local_sum * width;
        cout << "Thread " << tid << " (atomic) partial area = " << area << endl;

        #pragma omp atomic
        sum += local_sum;
    }
    return sum * width;
}

// Parallel with reduction
double compute_pi_parallel_reduction(int n, int method, int num_threads) {
    double a = 0.0, b = 1.0;
    double width = (b - a) / n;
    double sum = 0.0;

    #pragma omp parallel num_threads(num_threads)
    {
        double local_sum = 0.0;
        int tid = omp_get_thread_num();

        #pragma omp for reduction(+:sum)
        for (int i = 0; i < n; i++) {
            double x;
            if (method == 1) x = a + i * width;
            else if (method == 2) x = a + (i + 1) * width;
            else x = a + (i + 0.5) * width;
            sum += f(x);
            local_sum += f(x);
        }

        double area = local_sum * width;
        cout << "Thread " << tid << " (reduction) partial area = " << area << endl;
    }
    return sum * width;
}

int main() {
    int n;
    cout << "Enter the number of rectangles: ";
    cin >> n;

    int num_threads = 4; 
    double actual_pi = M_PI;
    cout << fixed << setprecision(8);

    for (int method = 1; method <= 3; method++) {

        cout<<"\t\t\t\t\n";
        cout << "n = " << n << ", Case " << method << endl;

        // Serial
        double start = omp_get_wtime();
        double pi_serial = compute_pi_serial(n, method);
        double end = omp_get_wtime();
        cout << "Serial: " << pi_serial 
             << " Error: " << fabs(actual_pi - pi_serial)
             << " Time: " << (end - start) << "s\n";

        // Parallel with reduction
        start = omp_get_wtime();
        double pi_red = compute_pi_parallel_reduction(n, method, num_threads);
        end = omp_get_wtime();
        cout << "Parallel (reduction): " << pi_red 
             << " Error: " << fabs(actual_pi - pi_red)
             << " Time: " << (end - start) << "s\n";

        // Parallel with critical
        start = omp_get_wtime();
        double pi_crit = compute_pi_parallel_critical(n, method, num_threads);
        end = omp_get_wtime();
        cout << "Parallel (critical): " << pi_crit 
             << " Error: " << fabs(actual_pi - pi_crit)
             << " Time: " << (end - start) << "s\n";

        // Parallel with atomic
        start = omp_get_wtime();
        double pi_atomic = compute_pi_parallel_atomic(n, method, num_threads);
        end = omp_get_wtime();
        cout << "Parallel (atomic): " << pi_atomic 
             << " Error: " << fabs(actual_pi - pi_atomic)
             << " Time: " << (end - start) << "s\n";
    }
    return 0;
}

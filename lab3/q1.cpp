#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    int choice;
    cout << "Enter 0 for Serial version, 1 for Parallel : ";
    cin >> choice;

    long long n = 100000000;  
    double step = 1.0 / (double)n;
    double integral = 0.0;

    double start_time, end_time;

    if (choice == 0) {
        start_time = omp_get_wtime();

        double x;
        for (long long i = 0; i < n; i++) {
            x = (i + 0.5) * step;
            integral += 4.0 / (1.0 + x * x);
        }
        integral *= step;

        end_time = omp_get_wtime();

        cout << "\nSerial Estimated value of pi = " << integral << endl;
        cout << "Time taken : " << (end_time - start_time) <<" s"<< endl;
    }
    else if (choice == 1) {
        start_time = omp_get_wtime();

        double x;
        omp_set_num_threads(4); 
        // Each thread keeps its local sum
        #pragma omp parallel private(x)
        {
            int tid = omp_get_thread_num();
            double local_sum = 0.0;

            #pragma omp for
            for (long long i = 0; i < n; i++) {
                x = (i + 0.5) * step;
                local_sum += 4.0 / (1.0 + x * x);
            }

            // Print and add safely
            #pragma omp critical
            {
                cout << "Thread " << tid << " partial sum = " << local_sum * step << endl;
                integral += local_sum;
            }
        }
        integral *= step;

        end_time = omp_get_wtime();

        cout << "\nParallel Estimated value of pi = " << integral << endl;
        cout << "Time taken : " << (end_time - start_time)<<" s" << endl;
    }
    return 0;
}

#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>
using namespace std;

// Function for generating random double between 0 and 1
inline double randDouble() {
    return (double)rand() / RAND_MAX;
}

int main() {
    srand(time(0));
    long long num_samples;
    int num_threads;

    cout << "Enter number of samples: ";
    cin >> num_samples;
    cout << "Enter number of threads: ";
    cin >> num_threads;

    long long count_serial = 0;
    double start_serial = omp_get_wtime();

    for (long long i = 0; i < num_samples; i++) {
        double x = randDouble();
        double y = randDouble();
        if (x * x + y * y <= 1.0) count_serial++;
    }

    double pi_serial = 4.0 * count_serial / num_samples;
    double end_serial = omp_get_wtime();

    cout << "\n[Serial Version]" << endl;
    cout << "Estimated Pi = " << pi_serial << endl;
    cout << "Time taken = " << (end_serial - start_serial) << " seconds\n" << endl;

    long long count_critical = 0;
    double start_critical = omp_get_wtime();

    #pragma omp parallel num_threads(num_threads)
    {
        long long local_count = 0;
        #pragma omp for
        for (long long i = 0; i < num_samples; i++) {
            double x = randDouble();
            double y = randDouble();
            if (x * x + y * y <= 1.0) local_count++;
        }
        #pragma omp critical
        {
            count_critical += local_count;
        }
    }

    double pi_critical = 4.0 * count_critical / num_samples;
    double end_critical = omp_get_wtime();

    cout << "[Parallel Version - Critical]" << endl;
    cout << "Estimated Pi = " << pi_critical << endl;
    cout << "Time taken = " << (end_critical - start_critical) << " seconds\n" << endl;

    long long count_atomic = 0;
    double start_atomic = omp_get_wtime();

    #pragma omp parallel for num_threads(num_threads)
    for (long long i = 0; i < num_samples; i++) {
        double x = randDouble();
        double y = randDouble();
        if (x * x + y * y <= 1.0) {
            #pragma omp atomic
            count_atomic++;
        }
    }

    double pi_atomic = 4.0 * count_atomic / num_samples;
    double end_atomic = omp_get_wtime();

    cout << "[Parallel Version - Atomic]" << endl;
    cout << "Estimated Pi = " << pi_atomic << endl;
    cout << "Time taken = " << (end_atomic - start_atomic) << " seconds\n" << endl;

    long long count_parallel = 0;
    double start_parallel = omp_get_wtime();

    #pragma omp parallel for reduction(+:count_parallel) num_threads(num_threads)
    for (long long i = 0; i < num_samples; i++) {
        double x = randDouble();
        double y = randDouble();
        if (x * x + y * y <= 1.0) count_parallel++;
    }

    double pi_parallel = 4.0 * count_parallel / num_samples;
    double end_parallel = omp_get_wtime();

    cout << "[Parallel Version - Reduction]" << endl;
    cout << "Estimated Pi = " << pi_parallel << endl;
    cout << "Time taken = " << (end_parallel - start_parallel) << " seconds\n" << endl;

    return 0;
}

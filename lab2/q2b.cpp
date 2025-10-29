#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    #pragma omp parallel
    {
        #pragma omp single
        cout << "Number of threads = " << omp_get_num_threads() << endl;
    }
    return 0;
}

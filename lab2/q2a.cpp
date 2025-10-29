#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        cout << "My aim is to become you : by Thread = "<< tid <<endl;
    }
    return 0;
}

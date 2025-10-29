#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    #pragma omp parallel
    {
        cout << "My Role Model is you" << endl;
    }
    return 0;
}

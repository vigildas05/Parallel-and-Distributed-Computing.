#include <stdio.h>
#include <omp.h>

int main() {
    int s = 0;

    #pragma omp parallel shared(s)
    {
        #pragma omp single
        s++;

        #pragma omp master
        s++;

        #pragma omp barrier

        #pragma omp single
        printf("s=%d\n", s);
    }
    return 0;
}

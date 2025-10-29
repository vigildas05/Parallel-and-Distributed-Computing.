#include <stdio.h>
#include <omp.h>

int main() {
    int t;
    t = 1;

    #pragma omp parallel
    {
        int x, y;
        x = 5;
        y = omp_get_thread_num();

        #pragma omp single
        t += x;
    }

    printf("%d\n", t);
    return 0;
}

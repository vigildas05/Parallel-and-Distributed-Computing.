#include <stdio.h>
#include <omp.h>

int main() {
    int i, j, k, l;
    static int arr[100][100][100][100];

    #pragma omp parallel for collapse(2)
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            for (k = 10; k < 100; k++) {
                for (l = 0; l < 100; l++) {
                    arr[i][j][k][l] = i + (j * 2) + arr[i][j][k - 10][l];
                }
            }
        }
    }

    printf("Done\n");
    return 0;
}

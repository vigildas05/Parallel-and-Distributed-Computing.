#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int **A, **B, **C; // Matrices to store pointers
int rowsA, colsA, rowsB, colsB;

void *multiplyRow(void *arg) {
    int row = *(int *)arg;
    for (int j = 0; j < colsB; j++) {
        C[row][j] = 0;
        for (int k = 0; k < colsA; k++) {
            C[row][j] += A[row][k] * B[k][j];
        }
    }
    free(arg); 
    return NULL;
}

int main() {
    printf("Enter rows and cols for Matrix A: ");
    scanf("%d %d", &rowsA, &colsA);
    printf("Enter rows and cols for Matrix B: ");
    scanf("%d %d", &rowsB, &colsB);

    if (colsA != rowsB) {
        printf("Matrix multiplication not possible!\n");
        return 1;
    }

    A = malloc(rowsA * sizeof(int *));
    B = malloc(rowsB * sizeof(int *));
    C = malloc(rowsA * sizeof(int *));
    for (int i = 0; i < rowsA; i++) {
        A[i] = malloc(colsA * sizeof(int));
        C[i] = malloc(colsB * sizeof(int));
    }
    for (int i = 0; i < rowsB; i++) {
        B[i] = malloc(colsB * sizeof(int));
    }

    printf("Enter Matrix A:\n");
    for (int i = 0; i < rowsA; i++)
        for (int j = 0; j < colsA; j++)
            scanf("%d", &A[i][j]);

    printf("Enter Matrix B:\n");
    for (int i = 0; i < rowsB; i++)
        for (int j = 0; j < colsB; j++)
            scanf("%d", &B[i][j]);

    pthread_t threads[rowsA];

    clock_t start, end;
    start = clock(); 

    for (int i = 0; i < rowsA; i++) {
        int *row = malloc(sizeof(int));
        *row = i;
        pthread_create(&threads[i], NULL, multiplyRow, row);
    }

    for (int i = 0; i < rowsA; i++) {
        pthread_join(threads[i], NULL);
    }

    end = clock(); 

    printf("Result Matrix:\n");
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    double execTime = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Execution time: %lf seconds\n", execTime);

    for (int i = 0; i < rowsA; i++) {
        free(A[i]);
        free(C[i]);
    }
    for (int i = 0; i < rowsB; i++) {
        free(B[i]);
    }
    free(A);
    free(B);
    free(C);

    return 0;
}
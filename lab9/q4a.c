#include <stdio.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n;
    if (rank == 0) {
        printf("Enter matrix/vector size : ");
        scanf("%d", &n);
    }

    // Broadcast n to all processes
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int A[n][n], x[n], local_A[n], local_y, y[n];

    if (rank == 0) {
        printf("Enter %d x %d matrix elements:\n", n, n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                scanf("%d", &A[i][j]);

        printf("Enter %d vector elements:\n", n);
        for (int i = 0; i < n; i++)
            scanf("%d", &x[i]);
    }

    // Broadcast the vector x to all processes
    MPI_Bcast(x, n, MPI_INT, 0, MPI_COMM_WORLD);

    // Scatter rows of A — each process gets one row
    MPI_Scatter(A, n, MPI_INT, local_A, n, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process computes its partial dot product
    local_y = 0;
    for (int i = 0; i < n; i++)
        local_y += local_A[i] * x[i];

    // Gather all partial results into y (visible to all)
    MPI_Allgather(&local_y, 1, MPI_INT, y, 1, MPI_INT, MPI_COMM_WORLD);

    // Each process prints the final result
    printf("Process %d: Partial result = %d\n", rank, local_y);
    if (rank == 0) {
        printf("\nFinal result vector y = [ ");
        for (int i = 0; i < n; i++)
            printf("%d ", y[i]);
        printf("]\n");
    }

    MPI_Finalize();
    return 0;
}

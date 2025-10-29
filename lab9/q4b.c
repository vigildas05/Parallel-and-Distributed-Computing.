#include <stdio.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    char B[4][4] = {
        {'A', 'B', 'C', 'D'},
        {'E', 'F', 'G', 'H'},
        {'I', 'J', 'K', 'L'},
        {'M', 'N', 'O', 'P'}
    };

    char local_row[4];

    // Scatter rows of B to each process
    MPI_Scatter(B, 4, MPI_CHAR, local_row, 4, MPI_CHAR, 0, MPI_COMM_WORLD);

    printf("Process %d received row: ", rank);
    for (int i = 0; i < 4; i++)
        printf("%c ", local_row[i]);
    printf("\n");

    MPI_Finalize();
    return 0;
}

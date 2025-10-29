#include <stdio.h>
#include <string.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int rank;
    char msg1[50], msg2[50];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {  // Process 0 = ISRO
        strcpy(msg1, "Chandrayaan-3");
        strcpy(msg2, "23-August-2023");

        MPI_Send(msg1, strlen(msg1) + 1, MPI_CHAR, 1, 0, MPI_COMM_WORLD);
        printf("ISRO (Process %d) sent message 1: %s\n", rank, msg1);

        MPI_Send(msg2, strlen(msg2) + 1, MPI_CHAR, 1, 1, MPI_COMM_WORLD);
        printf("ISRO (Process %d) sent message 2: %s\n", rank, msg2);
    }
    else if (rank == 1) {  // Process 1 = Moon
        MPI_Recv(msg1, 50, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Moon (Process %d) received message 1: %s\n", rank, msg1);

        MPI_Recv(msg2, 50, MPI_CHAR, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Moon (Process %d) received message 2: %s\n", rank, msg2);
    }

    MPI_Finalize();
    return 0;
}

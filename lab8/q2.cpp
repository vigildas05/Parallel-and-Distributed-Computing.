#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define V 5
#define INF 9999

void printMatrix(int dist[V][V]) {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF)
                printf("%7s", "INF");
            else
                printf("%7d", dist[i][j]);
        }
        printf("\n");
    }
}

// --------------------- SEQUENTIAL VERSION ---------------------
void floydWarshallSequential(int graph[V][V]) {
    int dist[V][V];

    // Initialize dist[] with input graph
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            dist[i][j] = graph[i][j];

    double start = omp_get_wtime();

    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }

    double end = omp_get_wtime();
    printf("\n--- Sequential Floyd–Warshall ---\n");
    printMatrix(dist);
    printf("\nSequential Time: %f seconds\n", end - start);
}

// --------------------- PARALLEL VERSION ---------------------
void floydWarshallParallel(int graph[V][V]) {
    int dist[V][V];

    // Initialize dist[] with input graph
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            dist[i][j] = graph[i][j];

    double start = omp_get_wtime();

    for (int k = 0; k < V; k++) {
        #pragma omp parallel for collapse(2) shared(dist, k)
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }

    double end = omp_get_wtime();
    printf("\n--- Parallel Floyd–Warshall (OpenMP) ---\n");
    printMatrix(dist);
    printf("\nParallel Time: %f seconds\n", end - start);
}

// --------------------- MAIN FUNCTION ---------------------
int main() {
    int graph[V][V] = {
    {0,   3,   8, INF,  -4},
    {INF, 0, INF,   1,   7},
    {INF, INF, 0,  -5, INF},
    {INF,   2, INF,  0, INF},
    {INF, INF, INF,  6,  0}
};


    // Sequential
    double seq_start = omp_get_wtime();
    floydWarshallSequential(graph);
    double seq_end = omp_get_wtime();
    double seq_time = seq_end - seq_start;

    // Parallel
    double par_start = omp_get_wtime();
    floydWarshallParallel(graph);
    double par_end = omp_get_wtime();
    double par_time = par_end - par_start;

    return 0;
}

#include <bits/stdc++.h>
#include <omp.h>
#include<iomanip>
using namespace std;
#define INF 999999

void dijkstra_serial(int **graph, int V, int src, vector<int> &dist) {
    vector<bool> visited(V, false);
    dist.assign(V, INF);
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1, minDist = INF;
        for (int i = 0; i < V; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        visited[u] = true;
        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
}

void dijkstra_parallel(int **graph, int V, int src, vector<int> &dist) {
    vector<bool> visited(V, false);
    dist.assign(V, INF);
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        int minDist = INF;

        // Parallel find minimum
        #pragma omp parallel
        {
            int local_u = -1;
            int local_min = INF;

            #pragma omp for nowait
            for (int i = 0; i < V; i++) {
                if (!visited[i] && dist[i] < local_min) {
                    local_min = dist[i];
                    local_u = i;
                }
            }

            #pragma omp critical
            {
                if (local_min < minDist) {
                    minDist = local_min;
                    u = local_u;
                }
            }
        }

        visited[u] = true;

        // Parallel distance update
        #pragma omp parallel for
        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
}

int main() {
    int V = 6;
    int **graph = new int*[V];
    for (int i = 0; i < V; i++) graph[i] = new int[V]{0};

    // Adjacency matrix for Test Case 1
    graph[0][1] = 5;    // s -> A
    graph[0][3] = -2;   // s -> C

    graph[1][2] = 1;    // A -> B
    graph[1][3] = 2;    // A -> C
    graph[1][4] = 4;    // A -> D

    graph[2][4] = -1;   // B -> D
    graph[2][5] = 3;    // B -> t

    graph[3][4] = 4;    // C -> D

    graph[4][5] = 1;    // D -> t

    vector<int> dist_serial, dist_parallel;

    double start, end;

    start = omp_get_wtime();
    dijkstra_serial(graph, V, 0, dist_serial);
    end = omp_get_wtime();
    double serial_time = end - start;

    start = omp_get_wtime();
    dijkstra_parallel(graph, V, 0, dist_parallel);
    end = omp_get_wtime();
    double parallel_time = end - start;
    cout<<setprecision(7)<<fixed;

    cout << "\nShortest distances from A (Serial):\n";
    for (int i = 0; i < V; i++) cout << "A -> " << char('A' + i) << " = " << dist_serial[i] << "\n";

    cout << "\nShortest distances from A (Parallel):\n";
    for (int i = 0; i < V; i++) cout << "A -> " << char('A' + i) << " = " << dist_parallel[i] << "\n";

    cout << "\nSerial Execution Time: " << serial_time << " s";
    cout << "\nParallel Execution Time: " << parallel_time << " s\n";

    return 0;
}

/**
 * @file dijkstra.c
 * @brief Implementation of Dijkstra's for the Shortest Path between towers.
 *
 * Used to find the lowest-latency route between a Source tower and
 * a Destination tower in the network.
 */

#include "graph.h"

/**
 * Finds the node with the minimum distance value from the source,
 * among nodes not yet included in the shortest-path set.
 */
int minDistance(int dist[], int sptSet[], int V) {
  int min = INF, min_index = -1;
  for (int v = 0; v < V; v++) {
    // Find the node closest to the 'frontier' of explored nodes
    if (sptSet[v] == 0 && dist[v] <= min) {
      min = dist[v], min_index = v;
    }
  }
  return min_index;
}

/**
 * Executes Dijkstra's algorithm with a path-backtracking logic.
 *
 * @param g Pointer to the graph.
 * @param src Starting tower ID.
 * @param dest Target tower ID.
 * @param execTime Average time in ms.
 */
void runDijkstra(Graph *g, int src, int dest, double *execTime) {
  // 10,000 runs to stabilize the timing benchmark
  int iterations = 10000;
  clock_t start = clock();

  int V = g->V;
  int dist[MAX_NODES];   // Shortest distance from src to i
  int sptSet[MAX_NODES]; // Shortest Path Tree set (explored nodes)
  int parent[MAX_NODES]; // For reconstructing the actual route

  for (int iter = 0; iter < iterations; iter++) {
    // Initialization
    for (int i = 0; i < V; i++) {
      dist[i] = INF;
      sptSet[i] = 0;
      parent[i] = -1;
    }

    dist[src] = 0;

    // Pathfinding loop
    for (int count = 0; count < V - 1; count++) {
      int u = minDistance(dist, sptSet, V);
      if (u < 0 || dist[u] == INF)
        break;

      sptSet[u] = 1;

      // Relaxation Step: Update neighbors of the current node
      for (int v = 0; v < V; v++) {
        if (!sptSet[v] && g->adj[u][v] && dist[u] != INF &&
            dist[u] + g->adj[u][v] < dist[v]) {
          dist[v] = dist[u] + g->adj[u][v];
          parent[v] = u;
        }
      }
    }
  }

  // 2. Reconstruct the path sequence (backtracking from Destination to Source)
  int path[MAX_NODES];
  int pathCount = 0;
  int curr = dest;

  if (dist[dest] != INF) {
    // Follow the parent pointers back to the source
    while (curr != -1) {
      path[pathCount++] = curr;
      curr = parent[curr];
    }
  }

  // 3. Reverse the order to get Source -> ... -> Destination
  for (int i = 0; i < pathCount / 2; i++) {
    int temp = path[i];
    path[i] = path[pathCount - i - 1];
    path[pathCount - i - 1] = temp;
  }

  clock_t end = clock();
  // High-precision average based on benchmarking iterations
  *execTime = (((double)(end - start)) / CLOCKS_PER_SEC * 1000.0) / iterations;

  saveDijkstraToJson(path, pathCount, dist[dest], src, dest, *execTime, V, g);
}

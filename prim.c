/**
 * @file prim.c
 * @brief Implementation of Prim's algorithm for Minimum Spanning Tree (MST).
 *
 * Prim's builds the MST by expanding from a single starting node,
 * always picking the closest reachable tower that isn't yet in the tree.
 */

#include "graph.h"

/**
 * Utility function to find the vertex with the minimum key value
 * from the set of vertices not yet included in MST.
 */
int minKey(int key[], int mstSet[], int V) {
  int min = INF, min_index = -1;
  for (int v = 0; v < V; v++) {
    // Find the tower with the lowest "key" (distance to the current cluster)
    if (mstSet[v] == 0 && key[v] < min) {
      min = key[v], min_index = v;
    }
  }
  return min_index;
}

/**
 * Executes Prim's algorithm with a benchmark loop.
 *
 * @param g Pointer to the graph structure.
 * @param execTime Pointer to store the average execution time in ms.
 */
void runPrim(Graph *g, double *execTime) {
  // Benchmarking: Run 10,000 times to get measurable micro-second precision
  int iterations = 10000;
  clock_t start = clock();

  int parent[MAX_NODES]; // Stores the constructed MST structure
  int key[MAX_NODES];    // Stores weight values used to pick min weight edges
  int mstSet[MAX_NODES]; // Tracks towers included in the MST
  int V = g->V;

  for (int iter = 0; iter < iterations; iter++) {
    // 1. Reset state for each iteration
    for (int i = 0; i < V; i++) {
      key[i] = INF;
      mstSet[i] = 0;
      parent[i] = -1;
    }

    // 2. Start expansion from the first tower (Node 0)
    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
      // Pick the minimum weight edge from reachable nodes
      int u = minKey(key, mstSet, V);
      if (u == -1)
        break; // Graph might be disconnected

      mstSet[u] = 1;

      // 3. Update the key values of adjacent towers
      for (int v = 0; v < V; v++) {
        // If weight is less than current key, update it
        if (g->adj[u][v] && mstSet[v] == 0 && g->adj[u][v] < key[v]) {
          parent[v] = u;
          key[v] = g->adj[u][v];
        }
      }
    }
  }

  // 4. Construct MST edge list from the 'parent' array for output
  Edge mstEdges[MAX_NODES];
  int mstCount = 0;
  int totalCost = 0;

  for (int i = 1; i < V; i++) {
    if (parent[i] != -1) {
      mstEdges[mstCount].u = parent[i];
      mstEdges[mstCount].v = i;
      mstEdges[mstCount].weight = g->adj[i][parent[i]];
      totalCost += mstEdges[mstCount].weight;
      mstCount++;
    }
  }

  clock_t end = clock();
  // Use the 10,000 runs to calculate a high-precision average
  *execTime = (((double)(end - start)) / CLOCKS_PER_SEC * 1000.0) / iterations;

  saveMSTToJson(mstEdges, mstCount, totalCost, "Prim", *execTime, V);
}

/**
 * @file kruskal.c
 * @brief Implementation of Kruskal's algorithm for Minimum Spanning Tree (MST).
 * 
 * This algorithm is used to connect all tower nodes with minimum total 
 * link weight while avoiding cycles. It uses a Disjoint Set Union (DSU) 
 * for cycle detection.
 */

#include "graph.h"

/* --- Disjoint Set Union (DSU) / Union-Find Logic --- */

typedef struct {
    int parent[MAX_NODES];
    int rank[MAX_NODES];
} DSU;

/**
 * Initializes the DSU where each tower starts as its own parent.
 */
void initDSU(DSU *d, int n) {
    for (int i = 0; i < n; i++) {
        d->parent[i] = i;
        d->rank[i] = 0;
    }
}

/**
 * Finds the representative of a set (with path compression).
 */
int find(DSU *d, int i) {
    if (d->parent[i] == i) return i;
    return d->parent[i] = find(d, d->parent[i]);
}

/**
 * Unites two sets based on rank to keep the tree shallow.
 */
void unite(DSU *d, int i, int j) {
    int root_i = find(d, i);
    int root_j = find(d, j);
    if (root_i != root_j) {
        if (d->rank[root_i] < d->rank[root_j]) d->parent[root_i] = root_j;
        else if (d->rank[root_i] > d->rank[root_j]) d->parent[root_j] = root_i;
        else { d->parent[root_i] = root_j; d->rank[root_j]++; }
    }
}

/**
 * Comparator for qsort to sort edges by weight ascending.
 */
int compareEdges(const void *a, const void *b) {
    return ((Edge *)a)->weight - ((Edge *)b)->weight;
}

/**
 * Executes Kruskal's algorithm with a benchmark loop.
 * 
 * @param g Pointer to the graph structure.
 * @param execTime Pointer to store the average execution time in ms.
 */
void runKruskal(Graph *g, double *execTime) {
    // Benchmarking: Run the algorithm 10,000 times for high-precision timing
    int iterations = 10000;
    clock_t start = clock();
    
    Edge mstEdges[MAX_NODES];
    int mstCount = 0;
    int totalCost = 0;

    for (int iter = 0; iter < iterations; iter++) {
        // 1. Sort all edges based on installation cost
        qsort(g->edges, g->E, sizeof(Edge), compareEdges);
        
        // 2. Clear previous set groupings
        DSU dsu;
        initDSU(&dsu, g->V);
        
        mstCount = 0;
        totalCost = 0;
        
        // 3. Iterate through sorted links and select if they don't form a loop
        for (int i = 0; i < g->E && mstCount < g->V - 1; i++) {
            int u = g->edges[i].u;
            int v = g->edges[i].v;
            
            // Cycle detection using Union-Find
            if (find(&dsu, u) != find(&dsu, v)) {
                unite(&dsu, u, v);
                mstEdges[mstCount++] = g->edges[i];
                totalCost += g->edges[i].weight;
            }
        }
    }
    
    clock_t end = clock();
    // Calculate average time per execution after 10,000 runs
    *execTime = (((double)(end - start)) / CLOCKS_PER_SEC * 1000.0) / iterations;
    
    // Save state from the final iteration to JSON
    saveMSTToJson(mstEdges, mstCount, totalCost, "Kruskal", *execTime, g->V);
}

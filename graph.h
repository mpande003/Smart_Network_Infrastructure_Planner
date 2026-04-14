/**
 * @file graph.h
 * @brief Core data structures and function definitions for the Mobile Tower
 * Optimizer.
 *
 * This header defines the graph representation (Adjacency Matrix + Edge List)
 * and the item structure for resource allocation.
 */

#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* --- Optimization Constraints --- */
#define MAX_NODES 100  // Maximum number of towers in the cluster
#define MAX_EDGES 1000 // Maximum number of possible links between towers
#define MAX_ITEMS 200  // Maximum number of equipment items for Knapsack
#define INF 999999     // Representation of infinity for pathfinding

/* --- Network Data Structures --- */

/**
 * @struct Edge
 * @brief Represents a physical link between two towers.
 */
typedef struct {
  int u, v;   // IDs of the connected towers
  int weight; // Installation cost or distance
} Edge;

/**
 * @struct Graph
 * @brief Unified graph structure supporting both edge-list and adjacency
 * matrix.
 */
typedef struct {
  int V, E;              // Count of active vertices (towers) and edges (links)
  Edge edges[MAX_EDGES]; // List of edges (used by Kruskal)
  int adj[MAX_NODES][MAX_NODES]; // Adjacency Matrix (used by Prim/Dijkstra)
} Graph;

/* --- Item Data Structures --- */

/**
 * @struct Item
 * @brief Represents network equipment for resource allocation (Knapsack).
 */
typedef struct {
  char name[20]; // Item name (e.g., "T3", "Router_A")
  double value;  // Performance benefit (Signal improvement)
  int weight;    // Resource cost (Budget/Power)
  double ratio;  // Value-per-cost ratio (Priority)
} Item;

/* --- Function Prototypes --- */

/* -- Setup Functions -- */
void initGraph(Graph *g, int V, int E);
void generateRandomData(Graph *g);
void loadEdgesFromFile(Graph *g, const char *filename, int limitV, int limitE);

/* -- MST Algorithms (Network Integrity) -- */
void runKruskal(Graph *g, double *execTime);
void runPrim(Graph *g, double *execTime);
void saveMSTToJson(Edge *mstEdges, int count, int totalCost,
                   const char *algoName, double execTime, int originalV);

/* -- Dijkstra (Shortest Path Routing) -- */
void runDijkstra(Graph *g, int src, int dest, double *execTime);
void saveDijkstraToJson(int *path, int pathCount, int totalDist, int src,
                        int dest, double execTime, int originalV, Graph *g);

/* -- Fractional Knapsack (Budget Allocation) -- */
void runKnapsack(double *execTime, int itemLimit, int capacity);
void saveKnapsackToJson(Item *selected, int count, double totalValue,
                        int capacity, double execTime);

#endif

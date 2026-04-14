/**
 * @file main.c
 * @brief Orchestrator for the Network Optimization Suite.
 * 
 * This file handles command-line arguments, data loading/generation, 
 * and serializing algorithm results to a JSON format (output.json) 
 * for frontend consumption.
 */

#include "graph.h"

/**
 * Initializes the graph's internal state.
 */
void initGraph(Graph *g, int V, int E) {
    g->V = V;
    g->E = E;
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            g->adj[i][j] = 0;
        }
    }
}

/**
 * Parses tower-to-tower connection data from a formatted text file.
 * Applies user-defined limits (Count/Density) to filter the graph.
 */
void loadEdgesFromFile(Graph *g, const char *filename, int limitV, int limitE) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return;

    int u, v, w;
    int edgeCount = 0;
    int maxNode = -1;

    while (fscanf(fp, "%d %d %d", &u, &v, &w) != EOF) {
        // Skip edges involving nodes that exceed the current Tower Limit
        if (u >= limitV || v >= limitV) continue;
        
        // Enforce the Link Density constraint
        if (edgeCount < MAX_EDGES && edgeCount < limitE) {
            g->edges[edgeCount].u = u;
            g->edges[edgeCount].v = v;
            g->edges[edgeCount].weight = w;
            
            // Populate the Adjacency Matrix for Prim/Dijkstra
            if (u < MAX_NODES && v < MAX_NODES) g->adj[u][v] = g->adj[v][u] = w;
            
            // Track the highest node index to determine the dynamic V
            if (u > maxNode) maxNode = u;
            if (v > maxNode) maxNode = v;
            edgeCount++;
        } else break;
    }
    g->E = edgeCount;
    g->V = (maxNode == -1) ? 0 : maxNode + 1;
    fclose(fp);
}

/**
 * Procedurally generates tower connections if no input file is present.
 */
void generateRandomData(Graph *g) {
    srand(time(0));
    int edgeCount = 0;
    while (edgeCount < g->E) {
        int u = rand() % g->V;
        int v = rand() % g->V;
        // Avoid self-loops and duplicate edges
        if (u != v && g->adj[u][v] == 0) {
            int weight = (rand() % 50) + 1;
            g->adj[u][v] = g->adj[v][u] = weight;
            g->edges[edgeCount].u = u;
            g->edges[edgeCount].v = v;
            g->edges[edgeCount].weight = weight;
            edgeCount++;
        }
    }
}

/**
 * Serializes MST results (Kruskal/Prim) to output.json.
 */
void saveMSTToJson(Edge *mstEdges, int count, int totalCost, const char *algoName, double execTime, int originalV) {
    FILE *fp = fopen("output.json", "w");
    if (!fp) return;
    fprintf(fp, "{\n  \"algorithm\": \"%s\",\n  \"total_cost\": %d,\n  \"execution_time\": %.4f,\n", algoName, totalCost, execTime);
    fprintf(fp, "  \"nodes_count\": %d,\n  \"edges_count\": %d,\n  \"graph_data\": {\n    \"nodes\": [\n", originalV, count);
    for (int i = 0; i < originalV; i++) fprintf(fp, "      {\"id\": %d, \"label\": \"T%d\"}%s\n", i, i, (i == originalV - 1) ? "" : ",");
    fprintf(fp, "    ],\n    \"edges\": [\n");
    // All MST edges are highlighted in Emerald Green (#10b981)
    for (int i = 0; i < count; i++) fprintf(fp, "      {\"from\": %d, \"to\": %d, \"label\": \"%d\", \"color\": \"#10b981\", \"width\": 3}%s\n", mstEdges[i].u, mstEdges[i].v, mstEdges[i].weight, (i == count - 1) ? "" : ",");
    fprintf(fp, "    ]\n  }\n}\n");
    fclose(fp);
}

/**
 * Serializes Dijkstra results, including path highlights.
 */
void saveDijkstraToJson(int *path, int pathCount, int totalDist, int src, int dest, double execTime, int originalV, Graph *g) {
    FILE *fp = fopen("output.json", "w");
    if (!fp) return;
    fprintf(fp, "{\n  \"algorithm\": \"Dijkstra\",\n  \"total_distance\": %d,\n  \"execution_time\": %.4f,\n", totalDist, execTime);
    fprintf(fp, "  \"source\": %d, \"destination\": %d,\n", src, dest);
    // Include the clear sequence of nodes for written route display
    fprintf(fp, "  \"path_sequence\": [");
    for (int i = 0; i < pathCount; i++) fprintf(fp, "%d%s", path[i], (i == pathCount-1) ? "" : ", ");
    fprintf(fp, "],\n  \"graph_data\": {\n    \"nodes\": [\n");
    for (int i = 0; i < originalV; i++) {
        int isPath = 0;
        for (int j = 0; j < pathCount; j++) if (path[j] == i) isPath = 1;
        // Optimal path nodes are Rose Red (#e11d48)
        fprintf(fp, "      {\"id\": %d, \"label\": \"T%d\", \"color\": \"%s\"}%s\n", i, i, isPath ? "#e11d48" : "#6366f1", (i == originalV - 1) ? "" : ",");
    }
    fprintf(fp, "    ],\n    \"edges\": [\n");
    for (int i = 0; i < g->E; i++) {
        int isPath = 0;
        // Check if this specific edge belongs to the calculated shortest path
        for (int j = 0; j < pathCount - 1; j++) {
            if ((path[j] == g->edges[i].u && path[j+1] == g->edges[i].v) ||
                (path[j] == g->edges[i].v && path[j+1] == g->edges[i].u)) isPath = 1;
        }
        fprintf(fp, "      {\"from\": %d, \"to\": %d, \"label\": \"%d\", \"color\": \"%s\", \"width\": %d}%s\n", 
                g->edges[i].u, g->edges[i].v, g->edges[i].weight, isPath ? "#e11d48" : "#000000", isPath ? 5 : 1, (i == g->E - 1) ? "" : ",");
    }
    fprintf(fp, "    ]\n  }\n}\n");
    fclose(fp);
}

/**
 * Serializes Fractional Knapsack allocation results.
 */
void saveKnapsackToJson(Item *selected, int count, double totalValue, int capacity, double execTime) {
    FILE *fp = fopen("output.json", "w");
    if (!fp) return;
    fprintf(fp, "{\n  \"algorithm\": \"Fractional Knapsack\",\n  \"total_value\": %.2f,\n  \"execution_time\": %.4f,\n  \"capacity\": %d,\n  \"items\": [\n", totalValue, execTime, capacity);
    for (int i = 0; i < count; i++) {
        fprintf(fp, "    {\"name\": \"%s\", \"weight\": %d, \"value\": %.2f, \"ratio\": %.4f}%s\n", 
                selected[i].name, selected[i].weight, selected[i].value, selected[i].ratio, (i == count - 1) ? "" : ",");
    }
    fprintf(fp, "  ]\n}\n");
    fclose(fp);
}

/**
 * Entry point. Routes control to appropriate algorithm modules based on CLI flags.
 */
int main(int argc, char *argv[]) {
    // Expected args: [algo] [src] [dest] [limitV] [limitE] [capacity]
    if (argc < 2) return 1;
    char *algo = argv[1];
    int src = (argc > 2) ? atoi(argv[2]) : 0;
    int dest = (argc > 3) ? atoi(argv[3]) : 5;
    int limitV = (argc > 4) ? atoi(argv[4]) : 20;
    int limitE = (argc > 5) ? atoi(argv[5]) : 100;
    int capacity = (argc > 6) ? atoi(argv[6]) : 500;
    
    Graph g;
    double execTime = 0;
    
    // Knapsack works with independent items, others require graph loading
    if (strcmp(algo, "knapsack") != 0) {
        FILE *fp = fopen("edges.txt", "r");
        if (fp) { 
            fclose(fp); 
            initGraph(&g, limitV, limitE); 
            loadEdgesFromFile(&g, "edges.txt", limitV, limitE); 
        } else { 
            initGraph(&g, limitV, limitE); 
            generateRandomData(&g); 
        }
    }

    // Module execution
    if (strcmp(algo, "kruskal") == 0) runKruskal(&g, &execTime);
    else if (strcmp(algo, "prim") == 0) runPrim(&g, &execTime);
    else if (strcmp(algo, "knapsack") == 0) runKnapsack(&execTime, limitV, capacity);
    else if (strcmp(algo, "dijkstra") == 0) runDijkstra(&g, src, dest, &execTime);
    
    return 0;
}

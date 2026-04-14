/**
 * @file knapsack.c
 * @brief Fractional Knapsack implementation for Resource Allocation.
 *
 * Used to optimize tower upgrades within a limited budget by selecting
 * towers that provide the highest "Signal Benefit" per unit of cost.
 */

#include "graph.h"

/**
 * Comparator to sort equipment items by their value/weight ratio descending.
 */
int compareItems(const void *a, const void *b) {
  Item *i1 = (Item *)a;
  Item *i2 = (Item *)b;
  // High-priority (higher ratio) items come first
  if (i1->ratio < i2->ratio)
    return 1;
  if (i1->ratio > i2->ratio)
    return -1;
  return 0;
}

/**
 * Executes the Greedy Fractional Knapsack algorithm with benchmarking.
 *
 * @param execTime Pointer to store the high-precision average runtime in ms.
 * @param itemLimit Max number of towers to consider (input from UI).
 * @param capacity Total available budget or power capacity.
 */
void runKnapsack(double *execTime, int itemLimit, int capacity) {
  // 10,000 iterations for benchmarking stability
  int iterations = 10000;
  clock_t start = clock();

  Item items[MAX_ITEMS];
  int n = 0;

  // 1. Data Loading: Read individual tower potential from knapsack.txt
  FILE *fp = fopen("knapsack.txt", "r");
  if (fp) {
    printf("Loading knapsack data...\n");
    char header[100];
    fgets(header, sizeof(header), fp);

    while (fscanf(fp, "%s %lf %d", items[n].name, &items[n].value,
                  &items[n].weight) != EOF) {
      // Priority formula: Benefit / Cost
      items[n].ratio = items[n].value / (double)items[n].weight;
      n++;
      if (n >= MAX_ITEMS || n >= itemLimit)
        break;
    }
    fclose(fp);
  } else {
    // Fallback: Randomly generate equipment if file is missing
    n = itemLimit;
    srand(time(0));
    for (int i = 0; i < n; i++) {
      sprintf(items[i].name, "Equipment_%d", i + 1);
      items[i].value = (rand() % 200) + 50;
      items[i].weight = (rand() % 50) + 10;
      items[i].ratio = items[i].value / (double)items[n].weight;
    }
  }

  double totalValue = 0;
  Item selected[MAX_ITEMS];
  int selectedCount = 0;
  int currentCap = capacity;

  for (int iter = 0; iter < iterations; iter++) {
    // 2. Sorting by Ratio (Highest benefit per unit cost first)
    qsort(items, n, sizeof(Item), compareItems);

    totalValue = 0;
    selectedCount = 0;
    currentCap = capacity;

    // 3. Selection Loop
    for (int i = 0; i < n; i++) {
      if (currentCap >= items[i].weight) {
        // Take item fully
        currentCap -= items[i].weight;
        totalValue += items[i].value;
        selected[selectedCount++] = items[i];
      } else {
        // If budget is partial, take a fraction of the remaining item
        if (currentCap > 0) {
          double fraction = (double)currentCap / items[i].weight;
          double takenValue = items[i].value * fraction;
          totalValue += takenValue;

          selected[selectedCount] = items[i];
          selected[selectedCount].weight = currentCap; // Proportional weight
          selected[selectedCount].value = takenValue;  // Proportional value
          selectedCount++;
          currentCap = 0;
        }
        break;
      }
    }
  }

  clock_t end = clock();
  // Benchmark calculation
  *execTime = (((double)(end - start)) / CLOCKS_PER_SEC * 1000.0) / iterations;

  saveKnapsackToJson(selected, selectedCount, totalValue, capacity, *execTime);
}

#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

// Path result structure
typedef struct {
    int* path;          // Array of node IDs in the path
    int path_length;    // Number of nodes in path
    double total_distance;
} PathResult;

// Function declarations
PathResult dijkstra_shortest_path(Graph* graph, int start, int end);
void print_path(PathResult* result, Graph* graph);
void free_path_result(PathResult* result);

#endif // DIJKSTRA_H

#ifndef GRAPH_H
#define GRAPH_H

#include <stddef.h>

#define MAX_NODES 400  // For a 20x20 grid

// Edge node in adjacency list
typedef struct EdgeNode {
    int dest;
    double weight;  // Distance/time to destination
    struct EdgeNode* next;
} EdgeNode;

// Graph structure (Adjacency List)
typedef struct {
    EdgeNode* adj_list[MAX_NODES];
    int num_nodes;
    int grid_size;  // e.g., 20 for a 20x20 grid
} Graph;

// Coordinate structure
typedef struct {
    int x;
    int y;
} Coordinate;

// Function declarations
Graph* create_graph(int grid_size);
void add_edge(Graph* graph, int src, int dest, double weight);
int coord_to_node(int x, int y, int grid_size);
Coordinate node_to_coord(int node, int grid_size);
void create_grid_graph(Graph* graph);
void print_graph(Graph* graph);
void destroy_graph(Graph* graph);
EdgeNode* get_neighbors(Graph* graph, int node);

#endif // GRAPH_H

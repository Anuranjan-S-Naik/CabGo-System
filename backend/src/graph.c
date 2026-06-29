#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../include/graph.h"

// Create a new graph
Graph* create_graph(int grid_size) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) return NULL;
    
    graph->grid_size = grid_size;
    graph->num_nodes = grid_size * grid_size;
    
    for (int i = 0; i < MAX_NODES; i++) {
        graph->adj_list[i] = NULL;
    }
    
    return graph;
}

// Convert (x, y) coordinates to node ID
int coord_to_node(int x, int y, int grid_size) {
    if (x < 0 || x >= grid_size || y < 0 || y >= grid_size) {
        return -1;
    }
    return y * grid_size + x;
}

// Convert node ID to (x, y) coordinates
Coordinate node_to_coord(int node, int grid_size) {
    Coordinate coord;
    coord.x = node % grid_size;
    coord.y = node / grid_size;
    return coord;
}

// Add an edge to the graph
void add_edge(Graph* graph, int src, int dest, double weight) {
    // Add edge from src to dest
    EdgeNode* new_node = (EdgeNode*)malloc(sizeof(EdgeNode));
    if (!new_node) return;
    
    new_node->dest = dest;
    new_node->weight = weight;
    new_node->next = graph->adj_list[src];
    graph->adj_list[src] = new_node;
}

// Create a grid-based city graph
void create_grid_graph(Graph* graph) {
    int size = graph->grid_size;
    
    // Create edges for each node
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int node = coord_to_node(x, y, size);
            
            // Connect to right neighbor
            if (x < size - 1) {
                int right = coord_to_node(x + 1, y, size);
                add_edge(graph, node, right, 1.0);  // Weight = 1
                add_edge(graph, right, node, 1.0);  // Bidirectional
            }
            
            // Connect to bottom neighbor
            if (y < size - 1) {
                int bottom = coord_to_node(x, y + 1, size);
                add_edge(graph, node, bottom, 1.0);
                add_edge(graph, bottom, node, 1.0);
            }
        }
    }
    
    printf("Grid graph created: %d nodes, %d x %d grid\n", 
           graph->num_nodes, size, size);
}

// Get neighbors of a node
EdgeNode* get_neighbors(Graph* graph, int node) {
    if (node < 0 || node >= graph->num_nodes) {
        return NULL;
    }
    return graph->adj_list[node];
}

// Print graph structure
void print_graph(Graph* graph) {
    printf("\n=== Graph Structure ===\n");
    printf("Grid Size: %d x %d\n", graph->grid_size, graph->grid_size);
    printf("Total Nodes: %d\n", graph->num_nodes);
    
    // Print sample connections
    for (int i = 0; i < 5 && i < graph->num_nodes; i++) {
        Coordinate coord = node_to_coord(i, graph->grid_size);
        printf("Node %d (%d,%d) -> ", i, coord.x, coord.y);
        
        EdgeNode* current = graph->adj_list[i];
        while (current != NULL) {
            Coordinate dest_coord = node_to_coord(current->dest, graph->grid_size);
            printf("%d(%d,%d):%.1f ", current->dest, dest_coord.x, dest_coord.y, current->weight);
            current = current->next;
        }
        printf("\n");
    }
}

// Destroy graph and free memory
void destroy_graph(Graph* graph) {
    for (int i = 0; i < MAX_NODES; i++) {
        EdgeNode* current = graph->adj_list[i];
        while (current != NULL) {
            EdgeNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(graph);
}

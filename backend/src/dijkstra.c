#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <float.h>
#include "../include/dijkstra.h"
#include "../include/min_heap.h"

#define INF DBL_MAX

// Dijkstra's shortest path algorithm
PathResult dijkstra_shortest_path(Graph* graph, int start, int end) {
    PathResult result;
    result.path = NULL;
    result.path_length = 0;
    result.total_distance = INF;
    
    if (start < 0 || start >= graph->num_nodes || end < 0 || end >= graph->num_nodes) {
        printf("Invalid start or end node!\n");
        return result;
    }
    
    // Initialize distances and predecessors
    double* dist = (double*)malloc(graph->num_nodes * sizeof(double));
    int* pred = (int*)malloc(graph->num_nodes * sizeof(int));
    int* visited = (int*)calloc(graph->num_nodes, sizeof(int));
    
    for (int i = 0; i < graph->num_nodes; i++) {
        dist[i] = INF;
        pred[i] = -1;
    }
    
    dist[start] = 0;
    
    // Create min-heap for efficient vertex selection
    MinHeap* heap = create_min_heap(graph->num_nodes);
    heap_insert(heap, start, 0, 0, 0);
    
    while (!is_heap_empty(heap)) {
        HeapNode min_node = heap_extract_min(heap);
        int u = min_node.cab_id;  // Using cab_id field for node ID
        
        if (visited[u]) continue;
        visited[u] = 1;
        
        if (u == end) break;  // Found shortest path to destination
        
        // Explore neighbors
        EdgeNode* neighbor = get_neighbors(graph, u);
        while (neighbor != NULL) {
            int v = neighbor->dest;
            double weight = neighbor->weight;
            
            if (!visited[v] && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pred[v] = u;
                heap_insert(heap, v, dist[v], 0, 0);
            }
            
            neighbor = neighbor->next;
        }
    }
    
    destroy_min_heap(heap);
    
    // Reconstruct path
    if (dist[end] == INF) {
        printf("No path found from %d to %d\n", start, end);
        free(dist);
        free(pred);
        free(visited);
        return result;
    }
    
    // Count path length
    int count = 0;
    int current = end;
    while (current != -1) {
        count++;
        current = pred[current];
    }
    
    // Build path array
    result.path = (int*)malloc(count * sizeof(int));
    result.path_length = count;
    result.total_distance = dist[end];
    
    current = end;
    for (int i = count - 1; i >= 0; i--) {
        result.path[i] = current;
        current = pred[current];
    }
    
    free(dist);
    free(pred);
    free(visited);
    
    return result;
}

// Print the path result
void print_path(PathResult* result, Graph* graph) {
    if (result->path == NULL || result->path_length == 0) {
        printf("No path available.\n");
        return;
    }
    
    printf("\n=== Shortest Path ===\n");
    printf("Distance: %.2f units\n", result->total_distance);
    printf("Path (%d nodes): ", result->path_length);
    
    for (int i = 0; i < result->path_length; i++) {
        Coordinate coord = node_to_coord(result->path[i], graph->grid_size);
        printf("(%d,%d)", coord.x, coord.y);
        if (i < result->path_length - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}

// Free path result memory
void free_path_result(PathResult* result) {
    if (result->path) {
        free(result->path);
        result->path = NULL;
    }
    result->path_length = 0;
    result->total_distance = 0;
}

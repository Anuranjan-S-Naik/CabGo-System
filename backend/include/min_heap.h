#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <stddef.h>

// Structure for heap elements (used for cab distance tracking)
typedef struct {
    int cab_id;
    double distance;
    int x;  // Cab x-coordinate
    int y;  // Cab y-coordinate
} HeapNode;

// Min-Heap structure
typedef struct {
    HeapNode* array;
    size_t size;
    size_t capacity;
} MinHeap;

// Function declarations
MinHeap* create_min_heap(size_t capacity);
void heap_insert(MinHeap* heap, int cab_id, double distance, int x, int y);
HeapNode heap_extract_min(MinHeap* heap);
HeapNode heap_peek(MinHeap* heap);
int is_heap_empty(MinHeap* heap);
void destroy_min_heap(MinHeap* heap);
void heapify_up(MinHeap* heap, int index);
void heapify_down(MinHeap* heap, int index);

#endif // MIN_HEAP_H

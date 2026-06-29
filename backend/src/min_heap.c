#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/min_heap.h"

// Create a new min-heap with given capacity
MinHeap* create_min_heap(size_t capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    if (!heap) return NULL;
    
    heap->array = (HeapNode*)malloc(capacity * sizeof(HeapNode));
    if (!heap->array) {
        free(heap);
        return NULL;
    }
    
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

// Heapify up to maintain min-heap property
void heapify_up(MinHeap* heap, int index) {
    if (index == 0) return;
    
    int parent = (index - 1) / 2;
    
    if (heap->array[index].distance < heap->array[parent].distance) {
        // Swap with parent
        HeapNode temp = heap->array[index];
        heap->array[index] = heap->array[parent];
        heap->array[parent] = temp;
        
        heapify_up(heap, parent);
    }
}

// Heapify down to maintain min-heap property
void heapify_down(MinHeap* heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    
    if (left < heap->size && heap->array[left].distance < heap->array[smallest].distance) {
        smallest = left;
    }
    
    if (right < heap->size && heap->array[right].distance < heap->array[smallest].distance) {
        smallest = right;
    }
    
    if (smallest != index) {
        // Swap
        HeapNode temp = heap->array[index];
        heap->array[index] = heap->array[smallest];
        heap->array[smallest] = temp;
        
        heapify_down(heap, smallest);
    }
}

// Insert a new element into the heap
void heap_insert(MinHeap* heap, int cab_id, double distance, int x, int y) {
    if (heap->size >= heap->capacity) {
        printf("Heap is full!\n");
        return;
    }
    
    heap->array[heap->size].cab_id = cab_id;
    heap->array[heap->size].distance = distance;
    heap->array[heap->size].x = x;
    heap->array[heap->size].y = y;
    
    heapify_up(heap, heap->size);
    heap->size++;
}

// Extract minimum element from heap
HeapNode heap_extract_min(MinHeap* heap) {
    HeapNode min = {-1, -1, -1, -1};
    
    if (heap->size == 0) {
        printf("Heap is empty!\n");
        return min;
    }
    
    min = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    
    if (heap->size > 0) {
        heapify_down(heap, 0);
    }
    
    return min;
}

// Peek at minimum element without removing
HeapNode heap_peek(MinHeap* heap) {
    HeapNode min = {-1, -1, -1, -1};
    
    if (heap->size > 0) {
        min = heap->array[0];
    }
    
    return min;
}

// Check if heap is empty
int is_heap_empty(MinHeap* heap) {
    return heap->size == 0;
}

// Destroy heap and free memory
void destroy_min_heap(MinHeap* heap) {
    if (heap) {
        if (heap->array) {
            free(heap->array);
        }
        free(heap);
    }
}

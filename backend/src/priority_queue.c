#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/priority_queue.h"

// Create a new priority queue
PriorityQueue* create_priority_queue(size_t capacity) {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    if (!pq) return NULL;
    
    pq->array = (PQNode*)malloc(capacity * sizeof(PQNode));
    if (!pq->array) {
        free(pq);
        return NULL;
    }
    
    pq->size = 0;
    pq->capacity = capacity;
    
    return pq;
}

// Compare two booking requests for priority
// Returns 1 if first has higher priority than second
static int has_higher_priority(BookingRequest* a, BookingRequest* b) {
    // Lower priority value = higher priority
    if (a->priority != b->priority) {
        return a->priority < b->priority;
    }
    
    // If same priority, earlier time = higher priority
    return difftime(a->request_time, b->request_time) < 0;
}

// Heapify up for priority queue
void pq_heapify_up(PriorityQueue* pq, int index) {
    if (index == 0) return;
    
    int parent = (index - 1) / 2;
    
    if (has_higher_priority(&pq->array[index].data, &pq->array[parent].data)) {
        // Swap
        PQNode temp = pq->array[index];
        pq->array[index] = pq->array[parent];
        pq->array[parent] = temp;
        
        pq_heapify_up(pq, parent);
    }
}

// Heapify down for priority queue
void pq_heapify_down(PriorityQueue* pq, int index) {
    int highest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    
    if (left < pq->size && has_higher_priority(&pq->array[left].data, &pq->array[highest].data)) {
        highest = left;
    }
    
    if (right < pq->size && has_higher_priority(&pq->array[right].data, &pq->array[highest].data)) {
        highest = right;
    }
    
    if (highest != index) {
        // Swap
        PQNode temp = pq->array[index];
        pq->array[index] = pq->array[highest];
        pq->array[highest] = temp;
        
        pq_heapify_down(pq, highest);
    }
}

// Enqueue a booking request
void pq_enqueue(PriorityQueue* pq, BookingRequest request) {
    if (pq->size >= pq->capacity) {
        printf("Priority queue is full!\n");
        return;
    }
    
    pq->array[pq->size].data = request;
    pq_heapify_up(pq, pq->size);
    pq->size++;
}

// Dequeue highest priority request
BookingRequest pq_dequeue(PriorityQueue* pq) {
    BookingRequest empty = {-1, -1, -1, -1, -1, -1, -1, -1, 0};
    
    if (pq->size == 0) {
        printf("Priority queue is empty!\n");
        return empty;
    }
    
    BookingRequest result = pq->array[0].data;
    pq->array[0] = pq->array[pq->size - 1];
    pq->size--;
    
    if (pq->size > 0) {
        pq_heapify_down(pq, 0);
    }
    
    return result;
}

// Peek at highest priority request
BookingRequest pq_peek(PriorityQueue* pq) {
    BookingRequest empty = {-1, -1, -1, -1, -1, -1, -1, -1, 0};
    
    if (pq->size > 0) {
        return pq->array[0].data;
    }
    
    return empty;
}

// Check if priority queue is empty
int is_pq_empty(PriorityQueue* pq) {
    return pq->size == 0;
}

// Print priority queue contents
void print_priority_queue(PriorityQueue* pq) {
    printf("\n=== Priority Queue (Bookings) ===\n");
    
    if (is_pq_empty(pq)) {
        printf("No pending bookings.\n");
        return;
    }
    
    printf("Total bookings: %zu\n", pq->size);
    
    for (size_t i = 0; i < pq->size; i++) {
        BookingRequest* req = &pq->array[i].data;
        printf("Booking #%d: User #%d, Cab #%d, Priority: %d, From (%d,%d) to (%d,%d)\n",
            req->booking_id, req->user_id, req->cab_id, req->priority,
            req->pickup_x, req->pickup_y, req->drop_x, req->drop_y);
    }
}

// Destroy priority queue
void destroy_priority_queue(PriorityQueue* pq) {
    if (pq) {
        if (pq->array) {
            free(pq->array);
        }
        free(pq);
    }
}

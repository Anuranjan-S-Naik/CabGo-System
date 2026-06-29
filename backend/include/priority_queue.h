#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <stddef.h>
#include <time.h>

// Booking request structure
typedef struct {
    int booking_id;
    int user_id;
    int cab_id;
    int pickup_x;
    int pickup_y;
    int drop_x;
    int drop_y;
    int priority;  // Lower value = higher priority (0=premium, 1=regular)
    time_t request_time;
} BookingRequest;

// Priority queue node
typedef struct {
    BookingRequest data;
} PQNode;

// Priority queue structure (using min-heap)
typedef struct {
    PQNode* array;
    size_t size;
    size_t capacity;
} PriorityQueue;

// Function declarations
PriorityQueue* create_priority_queue(size_t capacity);
void pq_enqueue(PriorityQueue* pq, BookingRequest request);
BookingRequest pq_dequeue(PriorityQueue* pq);
BookingRequest pq_peek(PriorityQueue* pq);
int is_pq_empty(PriorityQueue* pq);
void pq_heapify_up(PriorityQueue* pq, int index);
void pq_heapify_down(PriorityQueue* pq, int index);
void print_priority_queue(PriorityQueue* pq);
void destroy_priority_queue(PriorityQueue* pq);

#endif // PRIORITY_QUEUE_H

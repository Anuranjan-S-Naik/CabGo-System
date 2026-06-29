#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

#define QUEUE_CAPACITY 50

// Queue element structure
typedef struct {
    int user_id;
    int pickup_x;
    int pickup_y;
    int drop_x;
    int drop_y;
    int priority;  // For priority handling if needed
} QueueElement;

// Circular queue structure
typedef struct {
    QueueElement data[QUEUE_CAPACITY];
    int front;
    int rear;
    size_t size;
} Queue;

// Function declarations
Queue* create_queue();
int is_queue_empty(Queue* queue);
int is_queue_full(Queue* queue);
int enqueue(Queue* queue, QueueElement element);
QueueElement dequeue(Queue* queue);
QueueElement queue_peek(Queue* queue);
void print_queue(Queue* queue);
void destroy_queue(Queue* queue);

#endif // QUEUE_H

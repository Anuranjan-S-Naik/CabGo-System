#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/queue.h"

// Create a new queue
Queue* create_queue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (!queue) return NULL;
    
    queue->front = 0;
    queue->rear = -1;
    queue->size = 0;
    
    return queue;
}

// Check if queue is empty
int is_queue_empty(Queue* queue) {
    return queue->size == 0;
}

// Check if queue is full
int is_queue_full(Queue* queue) {
    return queue->size == QUEUE_CAPACITY;
}

// Enqueue an element
int enqueue(Queue* queue, QueueElement element) {
    if (is_queue_full(queue)) {
        printf("Queue is full! Cannot add more passengers.\n");
        return 0;
    }
    
    queue->rear = (queue->rear + 1) % QUEUE_CAPACITY;
    queue->data[queue->rear] = element;
    queue->size++;
    
    return 1;
}

// Dequeue an element
QueueElement dequeue(Queue* queue) {
    QueueElement empty = {-1, -1, -1, -1, -1, -1};
    
    if (is_queue_empty(queue)) {
        printf("Queue is empty!\n");
        return empty;
    }
    
    QueueElement element = queue->data[queue->front];
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    queue->size--;
    
    return element;
}

// Peek at front element
QueueElement queue_peek(Queue* queue) {
    QueueElement empty = {-1, -1, -1, -1, -1, -1};
    
    if (is_queue_empty(queue)) {
        return empty;
    }
    
    return queue->data[queue->front];
}

// Print queue contents
void print_queue(Queue* queue) {
    printf("\n=== Waiting Queue ===\n");
    
    if (is_queue_empty(queue)) {
        printf("No waiting passengers.\n");
        return;
    }
    
    printf("Queue size: %zu\n", queue->size);
    
    int index = queue->front;
    for (size_t i = 0; i < queue->size; i++) {
        QueueElement* elem = &queue->data[index];
        printf("User #%d: From (%d,%d) to (%d,%d)\n",
            elem->user_id, elem->pickup_x, elem->pickup_y,
            elem->drop_x, elem->drop_y);
        index = (index + 1) % QUEUE_CAPACITY;
    }
}

// Destroy queue
void destroy_queue(Queue* queue) {
    free(queue);
}

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <time.h>

// Ride record structure
typedef struct {
    int ride_id;
    int user_id;
    int cab_id;
    int pickup_x;
    int pickup_y;
    int drop_x;
    int drop_y;
    double fare;
    double distance;
    time_t timestamp;
} Ride;

// Doubly linked list node
typedef struct ListNode {
    Ride data;
    struct ListNode* next;
    struct ListNode* prev;
} ListNode;

// Linked list structure
typedef struct {
    ListNode* head;
    ListNode* tail;
    size_t size;
} LinkedList;

// Function declarations
LinkedList* create_linked_list();
void ll_append(LinkedList* list, Ride ride);
void ll_prepend(LinkedList* list, Ride ride);
int ll_delete(LinkedList* list, int ride_id);
Ride* ll_search(LinkedList* list, int ride_id);
void ll_get_user_history(LinkedList* list, int user_id);
void ll_print_all(LinkedList* list);
void destroy_linked_list(LinkedList* list);

#endif // LINKED_LIST_H

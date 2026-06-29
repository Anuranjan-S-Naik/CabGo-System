#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/linked_list.h"

// Create a new linked list
LinkedList* create_linked_list() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    if (!list) return NULL;
    
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    
    return list;
}

// Append a ride to the end of the list
void ll_append(LinkedList* list, Ride ride) {
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    if (!new_node) return;
    
    new_node->data = ride;
    new_node->next = NULL;
    new_node->prev = list->tail;
    
    if (list->tail == NULL) {
        // List is empty
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    
    list->size++;
}

// Prepend a ride to the beginning of the list
void ll_prepend(LinkedList* list, Ride ride) {
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    if (!new_node) return;
    
    new_node->data = ride;
    new_node->next = list->head;
    new_node->prev = NULL;
    
    if (list->head == NULL) {
        // List is empty
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->head->prev = new_node;
        list->head = new_node;
    }
    
    list->size++;
}

// Delete a ride by ID
int ll_delete(LinkedList* list, int ride_id) {
    ListNode* current = list->head;
    
    while (current != NULL) {
        if (current->data.ride_id == ride_id) {
            // Found the node to delete
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                list->head = current->next;
            }
            
            if (current->next) {
                current->next->prev = current->prev;
            } else {
                list->tail = current->prev;
            }
            
            free(current);
            list->size--;
            return 1;
        }
        current = current->next;
    }
    
    return 0;
}

// Search for a ride by ID
Ride* ll_search(LinkedList* list, int ride_id) {
    ListNode* current = list->head;
    
    while (current != NULL) {
        if (current->data.ride_id == ride_id) {
            return &(current->data);
        }
        current = current->next;
    }
    
    return NULL;
}

// Get all rides for a specific user
void ll_get_user_history(LinkedList* list, int user_id) {
    printf("\n=== Ride History for User #%d ===\n", user_id);
    
    ListNode* current = list->head;
    int count = 0;
    
    while (current != NULL) {
        if (current->data.user_id == user_id) {
            Ride* ride = &(current->data);
            printf("Ride #%d: Cab #%d, From (%d,%d) to (%d,%d), Fare: $%.2f, Distance: %.2f\n",
                ride->ride_id, ride->cab_id,
                ride->pickup_x, ride->pickup_y,
                ride->drop_x, ride->drop_y,
                ride->fare, ride->distance);
            count++;
        }
        current = current->next;
    }
    
    if (count == 0) {
        printf("No rides found.\n");
    } else {
        printf("Total rides: %d\n", count);
    }
}

// Print all rides
void ll_print_all(LinkedList* list) {
    printf("\n=== All Rides in History ===\n");
    
    ListNode* current = list->head;
    while (current != NULL) {
        Ride* ride = &(current->data);
        printf("Ride #%d: User #%d, Cab #%d, From (%d,%d) to (%d,%d), Fare: $%.2f\n",
            ride->ride_id, ride->user_id, ride->cab_id,
            ride->pickup_x, ride->pickup_y,
            ride->drop_x, ride->drop_y,
            ride->fare);
        current = current->next;
    }
    
    printf("Total rides: %zu\n", list->size);
}

// Destroy linked list and free memory
void destroy_linked_list(LinkedList* list) {
    ListNode* current = list->head;
    while (current != NULL) {
        ListNode* temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}

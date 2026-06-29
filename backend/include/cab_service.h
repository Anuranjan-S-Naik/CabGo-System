#ifndef CAB_SERVICE_H
#define CAB_SERVICE_H

#include "hash_table.h"
#include "min_heap.h"
#include "graph.h"
#include "dijkstra.h"
#include "priority_queue.h"
#include "linked_list.h"
#include "queue.h"

// Service context structure
typedef struct {
    HashTable* cab_table;
    HashTable* user_table;
    Graph* city_graph;
    LinkedList* ride_history;
    PriorityQueue* booking_queue;
    Queue* waiting_queue;
    int next_ride_id;
    int next_booking_id;
} CabService;

// Function declarations
CabService* create_cab_service(int grid_size);
void destroy_cab_service(CabService* service);

// Cab operations
void add_cab(CabService* service, int cab_id, const char* driver_name, 
             const char* license_plate, int x, int y);
void update_cab_location(CabService* service, int cab_id, int x, int y);
void set_cab_availability(CabService* service, int cab_id, int available);

// User operations
void add_user(CabService* service, int user_id, const char* name, 
              const char* email, const char* phone, const char* password);
User* login_user(CabService* service, const char* email, const char* password);

// Booking operations
int find_nearest_cabs(CabService* service, int pickup_x, int pickup_y, 
                      HeapNode* results, int max_results);
double calculate_distance(int x1, int y1, int x2, int y2);
double estimate_fare(double distance, double rate_per_unit);
int book_cab(CabService* service, int user_id, int pickup_x, int pickup_y, 
             int drop_x, int drop_y, int priority);
void complete_ride(CabService* service, int cab_id, int booking_id);

// Query operations
void get_user_ride_history(CabService* service, int user_id);
void show_all_cabs(CabService* service);
void show_available_cabs(CabService* service);

// Utility
void populate_sample_data(CabService* service);
void print_service_status(CabService* service);
void print_hash_tables(CabService* service);

#endif // CAB_SERVICE_H

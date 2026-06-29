#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "../include/cab_service.h"

#define FARE_RATE 15.0  // ₹ per distance unit

// Create cab service
CabService* create_cab_service(int grid_size) {
    CabService* service = (CabService*)malloc(sizeof(CabService));
    if (!service) return NULL;
    
    service->cab_table = create_hash_table();
    service->user_table = create_hash_table();
    service->city_graph = create_graph(grid_size);
    service->ride_history = create_linked_list();
    service->booking_queue = create_priority_queue(100);
    service->waiting_queue = create_queue();
    service->next_ride_id = 1;
    service->next_booking_id = 1;
    
    // Create city graph
    create_grid_graph(service->city_graph);
    
    return service;
}

// Destroy cab service
void destroy_cab_service(CabService* service) {
    if (service) {
        destroy_hash_table(service->cab_table);
        destroy_hash_table(service->user_table);
        destroy_graph(service->city_graph);
        destroy_linked_list(service->ride_history);
        destroy_priority_queue(service->booking_queue);
        destroy_queue(service->waiting_queue);
        free(service);
    }
}

// Add a new cab
void add_cab(CabService* service, int cab_id, const char* driver_name,
             const char* license_plate, int x, int y) {
    Cab cab;
    cab.cab_id = cab_id;
    strncpy(cab.driver_name, driver_name, 49);
    cab.driver_name[49] = '\0';
    strncpy(cab.license_plate, license_plate, 19);
    cab.license_plate[19] = '\0';
    cab.x = x;
    cab.y = y;
    cab.available = 1;
    
    ht_insert_cab(service->cab_table, &cab);
    printf("+ Added cab #%d: %s at (%d,%d)\n", cab_id, driver_name, x, y);
}

// Update cab location
void update_cab_location(CabService* service, int cab_id, int x, int y) {
    Cab* cab = ht_search_cab(service->cab_table, cab_id);
    if (cab) {
        cab->x = x;
        cab->y = y;
    }
}

// Set cab availability
void set_cab_availability(CabService* service, int cab_id, int available) {
    Cab* cab = ht_search_cab(service->cab_table, cab_id);
    if (cab) {
        cab->available = available;
    }
}

// Add a new user
void add_user(CabService* service, int user_id, const char* name,
              const char* email, const char* phone, const char* password) {
    User user;
    user.user_id = user_id;
    strncpy(user.name, name, 49);
    user.name[49] = '\0';
    strncpy(user.email, email, 49);
    user.email[49] = '\0';
    strncpy(user.phone, phone, 14);
    user.phone[14] = '\0';
    strncpy(user.password, password, 49);
    user.password[49] = '\0';
    
    ht_insert_user(service->user_table, &user);
    printf("+ Registered user #%d: %s\n", user_id, name);
}

// Login user
User* login_user(CabService* service, const char* email, const char* password) {
    User* user = ht_search_user_by_email(service->user_table, email);
    if (user && strcmp(user->password, password) == 0) {
        return user;
    }
    return NULL;
}

// Calculate Euclidean distance
double calculate_distance(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

// Estimate fare based on distance
double estimate_fare(double distance, double rate_per_unit) {
    return distance * rate_per_unit;
}

// Find nearest available cabs
int find_nearest_cabs(CabService* service, int pickup_x, int pickup_y,
                      HeapNode* results, int max_results) {
    MinHeap* heap = create_min_heap(100);
    
    // Iterate through all cabs and add available ones to heap
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = service->cab_table->buckets[i];
        while (current != NULL) {
            Cab* cab = (Cab*)current->data;
            if (cab && cab->available) {
                double dist = calculate_distance(cab->x, cab->y, pickup_x, pickup_y);
                heap_insert(heap, cab->cab_id, dist, cab->x, cab->y);
            }
            current = current->next;
        }
    }
    
    // Extract top N nearest cabs
    int count = 0;
    while (!is_heap_empty(heap) && count < max_results) {
        results[count] = heap_extract_min(heap);
        count++;
    }
    
    destroy_min_heap(heap);
    return count;
}

// Book a cab
int book_cab(CabService* service, int user_id, int pickup_x, int pickup_y,
             int drop_x, int drop_y, int priority) {
    // Check if user exists
    User* user = ht_search_user(service->user_table, user_id);
    if (!user) {
        printf("User #%d not found!\n", user_id);
        return -1;
    }
    
    // Find nearest available cab
    HeapNode nearest_cabs[5];
    int found = find_nearest_cabs(service, pickup_x, pickup_y, nearest_cabs, 5);
    
    if (found == 0) {
        printf("No available cabs found!\n");
        return -1;
    }
    
    int cab_id = nearest_cabs[0].cab_id;
    Cab* cab = ht_search_cab(service->cab_table, cab_id);
    
    // Calculate route using Dijkstra's algorithm
    int start_node = coord_to_node(pickup_x, pickup_y, service->city_graph->grid_size);
    int end_node = coord_to_node(drop_x, drop_y, service->city_graph->grid_size);
    
    PathResult path = dijkstra_shortest_path(service->city_graph, start_node, end_node);
    
    if (path.path == NULL) {
        printf("No route found!\n");
        return -1;
    }
    
    double fare = estimate_fare(path.total_distance, FARE_RATE);
    
    // Create booking request
    BookingRequest booking;
    booking.booking_id = service->next_booking_id++;
    booking.user_id = user_id;
    booking.cab_id = cab_id;
    booking.pickup_x = pickup_x;
    booking.pickup_y = pickup_y;
    booking.drop_x = drop_x;
    booking.drop_y = drop_y;
    booking.priority = priority;
    booking.request_time = time(NULL);
    
    // Add to priority queue
    pq_enqueue(service->booking_queue, booking);
    
    // Mark cab as busy
    set_cab_availability(service, cab_id, 0);
    
    printf("\n*** BOOKING CONFIRMED ***\n");
    printf("Booking ID: %d\n", booking.booking_id);
    printf("User: %s\n", user->name);
    printf("Cab: #%d (%s)\n", cab_id, cab->driver_name);
    printf("From: (%d,%d) to (%d,%d)\n", pickup_x, pickup_y, drop_x, drop_y);
    printf("Distance: %.2f units\n", path.total_distance);
    printf("Estimated Fare: $%.2f\n", fare);
    print_path(&path, service->city_graph);
    printf("************************\n");
    
    // Add to ride history
    Ride ride;
    ride.ride_id = service->next_ride_id++;
    ride.user_id = user_id;
    ride.cab_id = cab_id;
    ride.pickup_x = pickup_x;
    ride.pickup_y = pickup_y;
    ride.drop_x = drop_x;
    ride.drop_y = drop_y;
    ride.fare = fare;
    ride.distance = path.total_distance;
    ride.timestamp = time(NULL);
    
    ll_append(service->ride_history, ride);
    
    free_path_result(&path);
    
    return booking.booking_id;
}

// Complete a ride
void complete_ride(CabService* service, int cab_id, int booking_id) {
    set_cab_availability(service, cab_id, 1);
    printf("Ride completed! Cab #%d is now available.\n", cab_id);
}

// Get user ride history
void get_user_ride_history(CabService* service, int user_id) {
    ll_get_user_history(service->ride_history, user_id);
}

// Show all cabs
void show_all_cabs(CabService* service) {
    ht_print_all_cabs(service->cab_table);
}

// Show available cabs
void show_available_cabs(CabService* service) {
    printf("\n=== Available Cabs ===\n");
    int count = 0;
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = service->cab_table->buckets[i];
        while (current != NULL) {
            Cab* cab = (Cab*)current->data;
            if (cab && cab->available) {
                printf("Cab #%d: %s [%s] at (%d,%d)\n",
                    cab->cab_id, cab->driver_name, cab->license_plate,
                    cab->x, cab->y);
                count++;
            }
            current = current->next;
        }
    }
    
    printf("Total available: %d\n", count);
}

// Populate sample data
void populate_sample_data(CabService* service) {
    printf("\n=== Populating Sample Data ===\n");
    
    // Add users
    add_user(service, 1, "Alice Johnson", "alice@email.com", "1234567890", "pass123");
    add_user(service, 2, "Bob Smith", "bob@email.com", "9876543210", "pass456");
    add_user(service, 3, "Charlie Brown", "charlie@email.com", "5555555555", "pass789");
    
    // Add cabs (distributed across the grid)
    add_cab(service, 101, "Driver Raj", "MH01-AB1234", 2, 3);
    add_cab(service, 102, "Driver Priya", "MH01-CD5678", 8, 5);
    add_cab(service, 103, "Driver Amit", "MH01-EF9012", 15, 10);
    add_cab(service, 104, "Driver Sneha", "MH01-GH3456", 5, 15);
    add_cab(service, 105, "Driver Vikram", "MH01-IJ7890", 12, 7);
    add_cab(service, 106, "Driver Neha", "MH01-KL1122", 3, 18);
    add_cab(service, 107, "Driver Rohan", "MH01-MN3344", 18, 2);
    add_cab(service, 108, "Driver Pooja", "MH01-OP5566", 10, 12);
    
    printf("Sample data loaded successfully!\n");
}

// Print service status
void print_service_status(CabService* service) {
    printf("\n" "========================================\n");
    printf("      CAB BOOKING SYSTEM STATUS\n");
    printf("========================================\n");
    printf("Grid Size: %d x %d\n", service->city_graph->grid_size, 
           service->city_graph->grid_size);
    printf("Total Cabs: %zu\n", service->cab_table->size);
    printf("Total Users: %zu\n", service->user_table->size);
    printf("Total Rides: %zu\n", service->ride_history->size);
    printf("Pending Bookings: %zu\n", service->booking_queue->size);
    printf("========================================\n");
}

// Print hash table contents
void print_hash_tables(CabService* service) {
    ht_print_structure_cabs(service->cab_table);
    ht_print_structure_users(service->user_table);
}

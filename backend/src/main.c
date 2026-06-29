#include <stdio.h>
#include <stdlib.h>
#include "cab_service.h"

void print_menu() {
    printf("\n" "========================================\n");
    printf("     CAB BOOKING SYSTEM - MAIN MENU\n");
    printf("========================================\n");
    printf("1. View all cabs\n");
    printf("2. View available cabs\n");
    printf("3. Find nearest cabs\n");
    printf("4. Book a cab\n");
    printf("5. View ride history\n");
    printf("6. View system status\n");
    printf("7. Complete a ride (make cab available)\n");
    printf("8. View Hash Table Contents\n");
    printf("0. Exit\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

int main() {
    printf("========================================\n");
    printf("  WELCOME TO CAB BOOKING SYSTEM (C)\n");
    printf("========================================\n");
    printf("Demonstration of Data Structures:\n");
    printf("- Min-Heap: Find nearest cabs\n");
    printf("- Hash Table: Store cabs and users\n");
    printf("- Graph: City map representation\n");
    printf("- Dijkstra's Algorithm: Shortest routes\n");
    printf("- Queue (FIFO): Booking management\n");
    printf("- Linked List: Ride history\n");
    printf("- Waiting Queue: Passenger queue\n");
    printf("========================================\n\n");
    
    // Create cab service with 20x20 grid
    CabService* service = create_cab_service(20);
    
    // Populate sample data
    populate_sample_data(service);
    
    // Print initial status
    print_service_status(service);
    
    int choice;
    int running = 1;
    
    while (running) {
        print_menu();
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');  // Clear input buffer
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                show_all_cabs(service);
                break;
                
            case 2:
                show_available_cabs(service);
                break;
                
            case 3: {
                int x, y;
                printf("Enter pickup location (x y): ");
                scanf("%d %d", &x, &y);
                
                HeapNode nearest[5];
                int found = find_nearest_cabs(service, x, y, nearest, 5);
                
                printf("\n=== Nearest Cabs to (%d,%d) ===\n", x, y);
                for (int i = 0; i < found; i++) {
                    printf("%d. Cab #%d at (%d,%d) - Distance: %.2f\n",
                        i + 1, nearest[i].cab_id, nearest[i].x, nearest[i].y,
                        nearest[i].distance);
                }
                break;
            }
                
            case 4: {
                int user_id, pickup_x, pickup_y, drop_x, drop_y;
                
                printf("Enter user ID: ");
                scanf("%d", &user_id);
                
                printf("Enter pickup location (x y): ");
                scanf("%d %d", &pickup_x, &pickup_y);
                
                printf("Enter drop location (x y): ");
                scanf("%d %d", &drop_x, &drop_y);
                
                // Using FIFO queue - no priority needed
                book_cab(service, user_id, pickup_x, pickup_y, 
                        drop_x, drop_y, 1);  // Default priority = 1 (all equal)
                break;
            }
                
            case 5: {
                int user_id;
                printf("Enter user ID: ");
                scanf("%d", &user_id);
                
                get_user_ride_history(service, user_id);
                break;
            }
                
            case 6:
                print_service_status(service);
                show_all_cabs(service);
                break;
                
            case 7: {
                int cab_id, booking_id;
                printf("Enter cab ID: ");
                scanf("%d", &cab_id);
                printf("Enter booking ID: ");
                scanf("%d", &booking_id);
                
                complete_ride(service, cab_id, booking_id);
                break;
            }
            
            case 8:
                print_hash_tables(service);
                break;
                
            case 0:
                printf("\nThank you for using Cab Booking System!\n");
                running = 0;
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    // Cleanup
    destroy_cab_service(service);
    
    return 0;
}

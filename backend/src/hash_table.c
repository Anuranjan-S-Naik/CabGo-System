#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/hash_table.h"

// Create a new hash table
HashTable* create_hash_table() {
    HashTable* table = (HashTable*)malloc(sizeof(HashTable));
    if (!table) return NULL;
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
    table->size = 0;
    
    return table;
}

// Hash function using modulo
unsigned int hash_function(int key) {
    return key % TABLE_SIZE;
}

// Insert a cab into hash table
void ht_insert_cab(HashTable* table, Cab* cab) {
    unsigned int index = hash_function(cab->cab_id);
    
    HashNode* new_node = (HashNode*)malloc(sizeof(HashNode));
    if (!new_node) return;
    
    new_node->key = cab->cab_id;
    new_node->data = malloc(sizeof(Cab));
    memcpy(new_node->data, cab, sizeof(Cab));
    
    // Insert at beginning of chain
    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;
    table->size++;
}

// Insert a user into hash table
void ht_insert_user(HashTable* table, User* user) {
    unsigned int index = hash_function(user->user_id);
    
    HashNode* new_node = (HashNode*)malloc(sizeof(HashNode));
    if (!new_node) return;
    
    new_node->key = user->user_id;
    new_node->data = malloc(sizeof(User));
    memcpy(new_node->data, user, sizeof(User));
    
    // Insert at beginning of chain
    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;
    table->size++;
}

// Search for a cab by ID
Cab* ht_search_cab(HashTable* table, int cab_id) {
    unsigned int index = hash_function(cab_id);
    HashNode* current = table->buckets[index];
    
    while (current != NULL) {
        if (current->key == cab_id) {
            return (Cab*)current->data;
        }
        current = current->next;
    }
    
    return NULL;
}

// Search for a user by ID
User* ht_search_user(HashTable* table, int user_id) {
    unsigned int index = hash_function(user_id);
    HashNode* current = table->buckets[index];
    
    while (current != NULL) {
        if (current->key == user_id) {
            return (User*)current->data;
        }
        current = current->next;
    }
    
    return NULL;
}

// Search for a user by email (linear search through all buckets)
User* ht_search_user_by_email(HashTable* table, const char* email) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table->buckets[i];
        while (current != NULL) {
            User* user = (User*)current->data;
            if (user && strcmp(user->email, email) == 0) {
                return user;
            }
            current = current->next;
        }
    }
    return NULL;
}

// Delete an entry from hash table
int ht_delete(HashTable* table, int key) {
    unsigned int index = hash_function(key);
    HashNode* current = table->buckets[index];
    HashNode* prev = NULL;
    
    while (current != NULL) {
        if (current->key == key) {
            if (prev == NULL) {
                table->buckets[index] = current->next;
            } else {
                prev->next = current->next;
            }
            
            free(current->data);
            free(current);
            table->size--;
            return 1;
        }
        prev = current;
        current = current->next;
    }
    
    return 0;
}

// Print all cabs in hash table
void ht_print_all_cabs(HashTable* table) {
    printf("\n=== All Cabs in System ===\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table->buckets[i];
        while (current != NULL) {
            Cab* cab = (Cab*)current->data;
            if (cab) {
                printf("Cab #%d: %s [%s] at (%d,%d) - %s\n",
                    cab->cab_id, cab->driver_name, cab->license_plate,
                    cab->x, cab->y, cab->available ? "Available" : "Busy");
            }
            current = current->next;
        }
    }
}

// Print hash table structure with buckets (detailed view)
void ht_print_structure_cabs(HashTable* table) {
    printf("\n╔══════════════════════════════════════════════════════════════╗\n");
    printf("║         HASH TABLE STRUCTURE (CABS) - %d BUCKETS             ║\n", TABLE_SIZE);
    printf("╠══════════════════════════════════════════════════════════════╣\n");
    printf("║  Hash Function: key %% %d (modulo)                            ║\n", TABLE_SIZE);
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table->buckets[i];
        printf("Bucket[%2d]: ", i);
        
        if (current == NULL) {
            printf("EMPTY\n");
        } else {
            int first = 1;
            while (current != NULL) {
                Cab* cab = (Cab*)current->data;
                if (cab) {
                    if (!first) printf("            → ");
                    printf("Key=%d → {driver:\"%s\", status:%s, loc:(%d,%d)}\n",
                        current->key, cab->driver_name, 
                        cab->available ? "AVAILABLE" : "BUSY",
                        cab->x, cab->y);
                    first = 0;
                }
                current = current->next;
            }
        }
    }
    printf("\nTotal entries: %d\n", table->size);
}

// Print hash table structure with buckets for users
void ht_print_structure_users(HashTable* table) {
    printf("\n╔══════════════════════════════════════════════════════════════╗\n");
    printf("║         HASH TABLE STRUCTURE (USERS) - %d BUCKETS            ║\n", TABLE_SIZE);
    printf("╠══════════════════════════════════════════════════════════════╣\n");
    printf("║  Hash Function: key %% %d (modulo)                            ║\n", TABLE_SIZE);
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table->buckets[i];
        printf("Bucket[%2d]: ", i);
        
        if (current == NULL) {
            printf("EMPTY\n");
        } else {
            int first = 1;
            while (current != NULL) {
                User* user = (User*)current->data;
                if (user) {
                    if (!first) printf("            → ");
                    printf("Key=%d → {name:\"%s\", email:\"%s\"}\n",
                        current->key, user->name, user->email);
                    first = 0;
                }
                current = current->next;
            }
        }
    }
    printf("\nTotal entries: %d\n", table->size);
}

// Destroy hash table and free memory
void destroy_hash_table(HashTable* table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table->buckets[i];
        while (current != NULL) {
            HashNode* temp = current;
            current = current->next;
            free(temp->data);
            free(temp);
        }
    }
    free(table);
}

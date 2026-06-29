#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

#define TABLE_SIZE 100

// Cab structure
typedef struct {
    int cab_id;
    char driver_name[50];
    char license_plate[20];
    int x;  // Current x-coordinate
    int y;  // Current y-coordinate
    int available;  // 1 if available, 0 if busy
} Cab;

// User structure
typedef struct {
    int user_id;
    char name[50];
    char email[50];
    char phone[15];
    char password[50];
} User;

// Hash table node for chaining
typedef struct HashNode {
    int key;
    void* data;  // Can point to Cab or User
    struct HashNode* next;
} HashNode;

// Hash table structure
typedef struct {
    HashNode* buckets[TABLE_SIZE];
    size_t size;
} HashTable;

// Function declarations
HashTable* create_hash_table();
unsigned int hash_function(int key);
void ht_insert_cab(HashTable* table, Cab* cab);
void ht_insert_user(HashTable* table, User* user);
Cab* ht_search_cab(HashTable* table, int cab_id);
User* ht_search_user(HashTable* table, int user_id);
User* ht_search_user_by_email(HashTable* table, const char* email);
int ht_delete(HashTable* table, int key);
void destroy_hash_table(HashTable* table);
void ht_print_all_cabs(HashTable* table);
void ht_print_structure_cabs(HashTable* table);
void ht_print_structure_users(HashTable* table);

#endif // HASH_TABLE_H

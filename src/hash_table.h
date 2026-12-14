// hash_table.h

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

struct hash_node {
    const char *key;
    struct hash_node *next;
};

struct hash_table {
    struct hash_node **buckets;
    size_t count;
    size_t capacity;
};

// Hashes a string using a polynomial rolling hash with base 31 and 
// returns the hash value.
size_t hash_string(const char *key);

// Creates a new hash table and returns a pointer to it.
struct hash_table *create_hash_table(void);

// Checks if the hash table contains a particular key.
int hash_table_contains(const struct hash_table *table, const char *key);

// Inserts a key into the hash table if it does not already exist.
int hash_table_insert(struct hash_table *table, const char *key);

// Doubles the capacity of a hash table.
int resize_hash_table(struct hash_table *table);

// Frees the hash table without freeing the strings its keys point to.
void free_hash_table(struct hash_table *table);

#endif
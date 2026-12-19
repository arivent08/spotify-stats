// hash_table.h
// Spotify Stats
// Author: Felix
//
// Defines generic hash map data structures and declares
// functions for insertion, lookup, resizing and cleanup.

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>
#include <stdbool.h>

struct hash_node {
    const char *key;
    void *value;
    struct hash_node *next;
};

struct hash_table {
    struct hash_node **buckets;
    size_t count;
    size_t capacity;
    bool owns_keys;
};

// Hashes a string using a polynomial rolling hash with base 31 and 
// returns the hash value.
size_t hash_string(const char *key);

// Creates a new hash table and returns a pointer to it.
struct hash_table *create_hash_table(void);

// Checks if the hash table contains a particular key.
int hash_table_contains(const struct hash_table *table, const char *key);

// Returns the node associated with the given key, inserting it if absent.
// Sets *inserted to true if a new node was created, or false otherwise.
// Returns NULL if insertion fails.
// Newly inserted nodes have their value initialised to NULL.
struct hash_node *hash_table_insert(
    struct hash_table *table, 
    const char *key, 
    bool *inserted
);

// Doubles the capacity of a hash table.
int resize_hash_table(struct hash_table *table);

// Frees the hash table and its nodes.
// Uses free_value to free associated values if provided.
// Does not free key strings.
void free_hash_table(struct hash_table *table, void (*free_value)(void *));

// Returns the node associated with the given key,
// or NULL if the key does not exist.
struct hash_node *hash_table_lookup(
    const struct hash_table *table,
    const char *key
);

// Removes a node from the hash table, returning true if the node was 
// found and removed, and false if the node didn't exist
bool hash_table_remove(
    struct hash_table *table,
    const char *key,
    void (*free_value)(void *)
);

#endif
// hash_table.c
// Spotify Stats
// Author: Felix
//
// Implements a generic hash map using separate chaining
// and dynamic resizing.

#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "hash_table.h"

size_t hash_string(const char *key) {
    size_t hash = 0;
    
    for (size_t i = 0; key[i] != '\0'; i++) {
        size_t value = (unsigned char) key[i];
        hash = hash * 31 + value;
    }

    return hash;
}

struct hash_table *create_hash_table(void) {
    struct hash_table *table = malloc(sizeof(struct hash_table));

    if (table == NULL) {
        return NULL;
    }

    table->count = 0;
    table->capacity = 16;
    table->buckets = calloc(table->capacity, sizeof(struct hash_node *));

    if (table->buckets == NULL) {
        free(table);
        return NULL;
    }

    return table;
}

struct hash_node *hash_table_lookup(
    const struct hash_table *table,
    const char *key
) {
    size_t index = hash_string(key) % table->capacity;

    struct hash_node *curr = table->buckets[index];
    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    
    return NULL;
}

int hash_table_contains(const struct hash_table *table, const char *key) {
    return hash_table_lookup(table, key) != NULL;
}

struct hash_node *hash_table_insert(
    struct hash_table *table, 
    const char *key, 
    bool *inserted
) {
    struct hash_node *lookup_node = hash_table_lookup(table, key);
    if (lookup_node != NULL) {
        *inserted = false;
        return lookup_node;
    }

    if ((table->count + 1.0) / table->capacity > 0.75) {
        if (!resize_hash_table(table)) {
            *inserted = false;
            return NULL;
        }
    }

    struct hash_node *new_node = malloc(sizeof(struct hash_node));
    if (new_node == NULL) {
        *inserted = false;
        return NULL;
    }
    new_node->key = key;
    new_node->value = NULL;

    size_t index = hash_string(key) % table->capacity;
    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;

    table->count++;

    *inserted = true;
    return new_node;
}

int resize_hash_table(struct hash_table *table) {
    size_t new_capacity = table->capacity * 2;
    struct hash_node **new_buckets = 
        calloc(new_capacity, sizeof(struct hash_node *));
    if (new_buckets == NULL) {
        return 0;
    }

    for (size_t i = 0; i < table->capacity; i++) {
        struct hash_node *curr = table->buckets[i];
        while (curr != NULL) {
            struct hash_node *next = curr->next;

            size_t index = hash_string(curr->key) % new_capacity;
            curr->next = new_buckets[index];
            new_buckets[index] = curr;

            curr = next;
        }
    }

    free(table->buckets);
    table->buckets = new_buckets;
    table->capacity = new_capacity;

    return 1;
}

void free_hash_table(struct hash_table *table, void (*free_value)(void *)) {
    if (table == NULL) {
        return;
    }

    for (size_t i = 0; i < table->capacity; i++) {
        struct hash_node *curr = table->buckets[i];
        while (curr != NULL) {
            struct hash_node *next = curr->next;
            if (free_value != NULL && curr->value != NULL) {
                free_value(curr->value);
            }
            free(curr);
            curr = next;
        }
    }

    free(table->buckets);
    free(table);
}

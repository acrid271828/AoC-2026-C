#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 1024

typedef struct Entry {
    char *key;
    char *value;
    struct Entry *next;
} Entry;

typedef struct {
    Entry *buckets[TABLE_SIZE];
} StrHashMap;

// Helper for portable string duplication
static char* str_dup(const char *s) {
    char *copy = malloc(strlen(s) + 1);
    if (copy) strcpy(copy, s);
    return copy;
}

// djb2 string hash function
unsigned long hash_string(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TABLE_SIZE;
}

// Initialize the HashMap
StrHashMap* map_create() {
    return calloc(1, sizeof(StrHashMap));
}

// Insert or update a key-value pair
bool map_put(StrHashMap *map, const char *key, const char *value) {
    unsigned long index = hash_string(key);
    Entry *curr = map->buckets[index];

    // 1. If key already exists, overwrite its value
    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            char *new_val = str_dup(value);
            if (!new_val) return false;
            free(curr->value);
            curr->value = new_val;
            return true;
        }
        curr = curr->next;
    }

    // 2. Otherwise, create a new entry at the head of the bucket
    Entry *new_entry = malloc(sizeof(Entry));
    if (!new_entry) return false;

    new_entry->key = str_dup(key);
    new_entry->value = str_dup(value);
    if (!new_entry->key || !new_entry->value) {
        free(new_entry->key);
        free(new_entry->value);
        free(new_entry);
        return false;
    }

    new_entry->next = map->buckets[index];
    map->buckets[index] = new_entry;
    return true;
}

// Retrieve the value for a key (returns NULL if not found)
const char* map_get(StrHashMap *map, const char *key) {
    unsigned long index = hash_string(key);
    Entry *curr = map->buckets[index];

    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            return curr->value;
        }
        curr = curr->next;
    }
    return NULL;
}

// Remove a key-value pair
bool map_remove(StrHashMap *map, const char *key) {
    unsigned long index = hash_string(key);
    Entry *curr = map->buckets[index];
    Entry *prev = NULL;

    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            if (prev == NULL) {
                map->buckets[index] = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr->key);
            free(curr->value);
            free(curr);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

// Free all allocated memory
void map_free(StrHashMap *map) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *curr = map->buckets[i];
        while (curr != NULL) {
            Entry *temp = curr;
            curr = curr->next;
            free(temp->key);
            free(temp->value);
            free(temp);
        }
    }
    free(map);
}
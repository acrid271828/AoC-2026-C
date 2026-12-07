#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define INITIAL_CAPACITY 16
#define LOAD_FACTOR 0.75

typedef enum { EMPTY, OCCUPIED, DELETED } SlotStatus;

typedef struct {
    int value;
    SlotStatus status;
} HashSlot;

typedef struct {
    HashSlot *slots;
    size_t capacity;
    size_t size;
} HashSet;

// Hash function for integers
static size_t hash_int(int key, size_t capacity) {
    return ((unsigned int)key * 2654435761u) % capacity;
}

// Create a new hash set
HashSet *hashset_create(size_t capacity) {
    HashSet *set = malloc(sizeof(HashSet));
    if (!set) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    set->capacity = capacity;
    set->size = 0;
    set->slots = malloc(capacity * sizeof(HashSlot));
    if (!set->slots) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < capacity; i++) {
        set->slots[i].status = EMPTY;
    }
    return set;
}

// Resize hash set when load factor exceeded
static void hashset_resize(HashSet *set) {
    size_t new_capacity = set->capacity * 2;
    HashSlot *old_slots = set->slots;
    size_t old_capacity = set->capacity;

    set->slots = malloc(new_capacity * sizeof(HashSlot));
    if (!set->slots) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    set->capacity = new_capacity;
    set->size = 0;
    for (size_t i = 0; i < new_capacity; i++) {
        set->slots[i].status = EMPTY;
    }

    // Rehash old elements
    for (size_t i = 0; i < old_capacity; i++) {
        if (old_slots[i].status == OCCUPIED) {
            int val = old_slots[i].value;
            size_t idx = hash_int(val, set->capacity);
            while (set->slots[idx].status == OCCUPIED) {
                idx = (idx + 1) % set->capacity;
            }
            set->slots[idx].value = val;
            set->slots[idx].status = OCCUPIED;
            set->size++;
        }
    }
    free(old_slots);
}

// Add an integer to the hash set
bool hashset_add(HashSet *set, int value) {
    if ((double)set->size / set->capacity > LOAD_FACTOR) {
        hashset_resize(set);
    }
    size_t idx = hash_int(value, set->capacity);
    while (set->slots[idx].status != EMPTY) {
        if (set->slots[idx].status == OCCUPIED && set->slots[idx].value == value) {
            return false; // Already exists
        }
        idx = (idx + 1) % set->capacity;
    }
    set->slots[idx].value = value;
    set->slots[idx].status = OCCUPIED;
    set->size++;
    return true;
}

// Check if value exists
bool hashset_contains(HashSet *set, int value) {
    size_t idx = hash_int(value, set->capacity);
    size_t start = idx;
    while (set->slots[idx].status != EMPTY) {
        if (set->slots[idx].status == OCCUPIED && set->slots[idx].value == value) {
            return true;
        }
        idx = (idx + 1) % set->capacity;
        if (idx == start) break; // Full loop
    }
    return false;
}

// Remove a value
bool hashset_remove(HashSet *set, int value) {
    size_t idx = hash_int(value, set->capacity);
    size_t start = idx;
    while (set->slots[idx].status != EMPTY) {
        if (set->slots[idx].status == OCCUPIED && set->slots[idx].value == value) {
            set->slots[idx].status = DELETED;
            set->size--;
            return true;
        }
        idx = (idx + 1) % set->capacity;
        if (idx == start) break;
    }
    return false;
}

long hashset_sum(HashSet* set){
    long sum = 0;
    for(size_t i = 0; i < set->capacity; i++){
        if (set->slots[i].status == OCCUPIED){
            sum += set->slots[i].value;
        }
    }
    return sum;
}

// Free memory
void hashset_free(HashSet *set) {
    free(set->slots);
    free(set);
}
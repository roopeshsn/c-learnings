#include "set.h"
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

// Set should contain unique numbers or characters
struct IntSet{
    int *data;
    int size;
    int capacity;
};

IntSet* set_init(int capacity) {
    IntSet *new_set = malloc(sizeof(IntSet));
    new_set->size = 0;
    new_set->capacity = capacity;
    new_set->data = malloc(sizeof(capacity) * sizeof(int));
    return new_set;
}

void set_free(IntSet *set) {
    free(set->data);
    set->data = NULL;
    set->size = 0;
    set->capacity = 0;
}

int set_contains(IntSet *set, int value) {
    for(int i = 0; i < set->size; i++) {
        if(set->data[i] == value) {
            return 1;
        }
    }
    return -1;
} 

bool set_insert(IntSet *set, int value) {
    if (set_contains(set, value)) {
        return false; // Already exists
    }
    // handle overflow
    if(set->size == set->capacity) {
        int new_capacity = set->capacity * 2;
        int *new_data = realloc(set->data, new_capacity * sizeof(int));
        if(new_data == NULL) {
            return false;
        }
        set->data = new_data;
        set->capacity = new_capacity;
    }
    set->data[set->size] = value;
    set->size++;
    return true;
}

int set_remove(IntSet *set, int value) {
    for(int i = 0; i < set->size; i++) {
        if(set->data[i] == value) {
            set->data[i] = set->data[set->size-1]; // replacing the index with the last element in the array last index.
            set->size--;
            return 1;
        }
    }
    return -1;
}
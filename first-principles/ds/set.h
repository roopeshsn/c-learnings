#ifndef SET_H
#define SET_H

#include<stdbool.h>

// typedef struct {
//     int *data;
//     int size;
//     int capacity;
// } IntSet;

typedef struct IntSet IntSet;
IntSet* set_init(int capacity);
void set_free(IntSet *set);
int set_contains(IntSet *set, int value);
bool set_insert(IntSet *set, int value);
int set_remove(IntSet *set, int value);

#endif
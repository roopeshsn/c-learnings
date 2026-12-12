#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 128

typedef struct {
    unsigned char *values;
    bool used[SIZE];
    size_t value_size;
} Map;

bool map_init(Map *map, size_t value_size) {
    map->value_size = value_size;
    map->values = malloc(SIZE * value_size);

    if (map->values == NULL) {
        return false;
    }

    for (int i = 0; i < SIZE; i++) {
        map->used[i] = false;
    }

    return true;
}
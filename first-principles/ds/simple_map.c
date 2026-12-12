#include <stdio.h>
#include <stdbool.h>

#define SIZE 128

typedef struct {
    int values[SIZE];
    bool used[SIZE];
} Map;

void map_init(Map *map) {
    for (int i = 0; i < SIZE; i++) {
        map->used[i] = false;
    }
}

bool map_put(Map *map, int key, int value) {
    if (key < 1 || key > SIZE) {
        return false;
    }
    int index = key - 1;
    map->values[index] = value;
    map->used[index] = true;
    return true;
}

bool map_get(Map *map, int key, int *out_value) {
    if (key < 1 || key > SIZE) {
        return false;
    }
    int index = key - 1;
    if (!map->used[index]) {
        return false;
    }
    *out_value = map->values[index];
    return true;
}

bool map_remove(Map *map, int key) {
    if (key < 1 || key > SIZE) {
        return false;
    }
    int index = key - 1;
    if (!map->used[index]) {
        return false;
    }
    map->used[index] = false;
    return true;
}

int main(void) {
    Map map;
    map_init(&map);

    map_put(&map, 1, 100);
    map_put(&map, 2, 200);
    map_put(&map, 128, 999);

    int value;

    if (map_get(&map, 2, &value)) {
        printf("key 2 = %d\n", value);
    }

    map_put(&map, 2, 777);

    if (map_get(&map, 2, &value)) {
        printf("key 2 after update = %d\n", value);
    }

    map_remove(&map, 1);

    if (!map_get(&map, 1, &value)) {
        printf("key 1 not found\n");
    }

    return 0;
}
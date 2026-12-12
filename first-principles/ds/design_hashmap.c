#include<stdio.h>
#include<stdlib.h>
#include <stdint.h>

typedef struct Entry {
    int key;
    int value;
    int used;
} Entry;

typedef struct {
    Entry *data;
    int capacity;
} HashMap;

HashMap* create_hashmap(int capacity) {
    HashMap *hashmap = malloc(sizeof(HashMap));
    // hashmap->data = malloc(capacity * sizeof(Entry));
    // for (int i = 0; i < capacity; i++) {
    //     hashmap->data[i].used = 0;
    // }
    hashmap->data = calloc(capacity, sizeof(Entry));
    hashmap->capacity = capacity;
    return hashmap;
}

int hash_function(int key, int capacity) {
    return ((uint64_t)key) & (capacity - 1); // say key is 10 and capacity is 16 then (10 & 15)
}

void insert(HashMap *map, int key, int value) {
    int idx = hash_function(key, map->capacity);
    while(map->data[idx].used) {
        if(map->data[idx].key == key) {
            map->data[idx].value = value;
        }
        idx = (idx + 1) & (map->capacity - 1);
    }
    map->data[idx].used = 1;
    map->data[idx].key = key;
    map->data[idx].value = value;
}

void free_map(HashMap *map) {
    free(map->data);
    free(map);
}

int get(HashMap *map, int key) {
    int idx = hash_function(key, map->capacity);
    while(map->data[idx].used) {
        if(map->data[idx].key == key) {
            return map->data[idx].value;
        }
        idx = (idx + 1) & (map->capacity - 1);
    }
    return -1;
}

int main() {
    HashMap* hashmap = create_hashmap(64);
    insert(hashmap, 10, 21);
    insert(hashmap, 25, 30);
    int res = get(hashmap, 25);
    printf("%d\n", res);
    free_map(hashmap);
}
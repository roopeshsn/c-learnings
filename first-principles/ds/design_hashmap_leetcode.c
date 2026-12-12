#include <stdio.h>
#include <stdlib.h>

#define SIZE 1000001

typedef struct {
    int *data;
} MyHashMap;

MyHashMap* myHashMapCreate() {
    MyHashMap *obj = (MyHashMap *)malloc(sizeof(MyHashMap));
    obj->data = (int *)malloc(sizeof(int) * SIZE);

    for (int i = 0; i < SIZE; i++) {
        obj->data[i] = -1;
    }

    return obj;
}

void myHashMapPut(MyHashMap* obj, int key, int value) {
    obj->data[key] = value;
}

int myHashMapGet(MyHashMap* obj, int key) {
    return obj->data[key];
}

void myHashMapRemove(MyHashMap* obj, int key) {
    obj->data[key] = -1;
}

void myHashMapFree(MyHashMap* obj) {
    free(obj->data);
    free(obj);
}

int main() {
    MyHashMap *map = myHashMapCreate();
    myHashMapPut(map, 1, 10);
    myHashMapPut(map, 2, 20);
    myHashMapPut(map, 3, 20);
    printf("%d\n", myHashMapGet(map, 2));
    myHashMapFree(map);
    return 0;
}
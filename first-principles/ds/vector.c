#include<stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} Vector;

void init_vector(Vector *nums) {
    nums->size = 0;
    nums->capacity = 2;
    nums->data = malloc(nums->capacity * sizeof(int));
    if (nums->data == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
}

void push(Vector *nums, int value) {
    if(nums->size == nums->capacity) {
        nums->capacity *= 2;
        int *temp = realloc(nums->data, nums->capacity * sizeof(int));
        if (temp == NULL) {
            printf("Memory reallocation failed\n");
            free(nums->data);
            exit(1);
        }
        nums->data = temp;
    }
    nums->data[nums->size] = value;
    nums->size++;
}

int get(Vector *nums, size_t index) {
    if (index >= nums->size) {
        printf("Index out of bounds\n");
        exit(1);
    }
    return nums->data[index];
}

void set(Vector *nums, size_t index, int value) {
    if (index >= nums->size) {
        printf("Index out of bounds\n");
        exit(1);
    }
    nums->data[index] = value;
}

void print(Vector *nums) {
    for (size_t i = 0; i < nums->size; i++) {
        printf("%d ", nums->data[i]);
    }
    printf("\n");
}

void vector_free(Vector *nums)
{
    free(nums->data);
    nums->data = NULL;
    nums->size = 0;
    nums->capacity = 0;
}

int main() {
    Vector v;
    init_vector(&v);
    push(&v, 10);
    push(&v, 20);
    push(&v, 30);
    push(&v, 40);
    push(&v, 50);

    printf("Vector elements: ");
    print(&v);

    printf("Element at index 2: %d\n", get(&v, 2));

    set(&v, 2, 99);

    printf("After update: ");
    print(&v);

    printf("Size: %zu\n", v.size);
    printf("Capacity: %zu\n", v.capacity);

    vector_free(&v);

    return 0;
}
#include<stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int size;
    int capacity;
} Stack;

Stack* create_stack(int capacity) {
    if (capacity <= 0) {
        return NULL;
    }
    Stack *stack = malloc(sizeof(Stack));
    if (stack == NULL) {
        return NULL;
    }
    stack->arr = malloc(capacity * sizeof(int));
    if (stack->arr == NULL) {
        free(stack);
        return NULL;
    }
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

int push(Stack *stack, int val) {
    // int *ptr = stack->arr;
    // for(int i = 0; i < stack->size; i++) {
    //     ptr++;
    // }
    // if(stack->size < stack->capacity) {
    //     *ptr = val;
    //     stack->size += 1; 
    // }

    // int *ptr = stack->arr + stack->size;
    // *ptr = val;

    // stack->size++;

    if(stack == NULL || stack->arr == NULL) {
        return 0;
    }
    if (stack->size >= stack->capacity) {
        return 0; // stack full
    }
    stack->arr[stack->size] = val;
    stack->size++;

    return 1;
}

int pop(Stack *stack, int *out) {
    if(stack == NULL || stack->arr == NULL || out == NULL) {
        return 0;
    }
    if (stack->size == 0) {
        return 0;   // stack is empty
    }
    *out = stack->arr[stack->size - 1];
    stack->size--;
    return 1;
}

void free_stack(Stack *stack) {
    if (stack != NULL) {
        free(stack->arr);
        free(stack);
    }
}

void print(Stack *stack) {
    for(int i = 0; i < stack->size; i++) {
        printf("%d ", stack->arr[i]);
    }
    printf("\n");
}

int main() {
    Stack *stack = create_stack(100);
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    push(stack, 40);
    print(stack);
    int last;
    pop(stack, &last);
    printf("%d\n", last);
    print(stack);
    free_stack(stack);
}
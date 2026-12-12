#include<stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int size;
    int front;
    int capacity;
} Queue;

Queue* create_queue(int capacity) {
    if(capacity <= 0) {
        return NULL;
    }
    Queue *queue = malloc(sizeof(Queue));
    if(queue == NULL) {
        return NULL;
    }
    queue->arr = malloc(capacity * sizeof(int));
    if(queue->arr == NULL) {
        free(queue);
        return NULL;
    }
    queue->front = 0;
    queue->size = 0;
    queue->capacity = capacity;
    return queue;
}

int push(Queue *queue, int val) {
    if(queue == NULL || queue->arr == NULL) {
        return 0;
    }
    if(queue->size >= queue->capacity) {
        return 0;
    }
    int rear = (queue->front + queue->size) % queue->capacity;
    queue->arr[rear] = val;
    queue->size++;
    return 1;
}

int pop(Queue *queue, int *out) {
    if(queue == NULL || queue->arr == NULL || out == NULL) {
        return 0;
    }
    if(queue->size == 0) {
        return 0;
    }
    *out = queue->arr[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return 1;
}

int peek(Queue *queue, int *out) {
    if(queue == NULL || queue->arr == NULL || out == NULL) {
        return 0;
    }
    if(queue->size == 0) {
        return 0;
    }
    *out = queue->arr[queue->front];
    return 1;
}

// the below pop function is O(n)
// int push(Queue *queue, int val) {
//     if(queue == NULL || queue->arr == NULL) {
//         return 0;
//     }
//     if(queue->size >= queue->capacity) {
//         return 0;
//     }
//     queue->arr[queue->size] = val;
//     queue->size++;
//     return 1;
// }

// the below pop function is O(n)
// int pop(Queue *queue, int *out) {
//     if(queue == NULL || queue->arr == NULL || out == NULL) {
//         return 0;
//     }
//     if(queue->size == 0) {
//         return 0;
//     }
//     *out = queue->arr[0];
//     int i = 1;
//     while(i < queue->size) {
//         queue->arr[i-1] = queue->arr[i];
//         i++;
//     }
//     queue->size--;
//     return 1;
// }

int is_empty(Queue *queue) {
    return queue == NULL || queue->size == 0;
}

int is_full(Queue *queue) {
    return queue != NULL && queue->size == queue->capacity;
}

void print_queue(Queue *queue) {
    if (queue == NULL || queue->arr == NULL) {
        return;
    }
    for (int i = 0; i < queue->size; i++) {
        int index = (queue->front + i) % queue->capacity;
        printf("%d ", queue->arr[index]);
    }
    printf("\n");
}

void free_queue(Queue *queue) {
    if (queue != NULL) {
        free(queue->arr);
        free(queue);
    }
}

int main() {
    Queue *queue = create_queue(20);
    push(queue, 10);
    push(queue, 20);
    push(queue, 30);
    push(queue, 40);
    push(queue, 50);
    print_queue(queue);
    int first;
    pop(queue, &first);
    printf("%d\n", first);
    print_queue(queue);
    free_queue(queue);
    return 0;
}
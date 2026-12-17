#include "queue.h"

#include <stdlib.h>
#include <string.h>

typedef struct Node {
    void *data;
    struct Node *next;
} Node;

struct Queue {
    Node *front;
    Node *rear;
    size_t elem_size;
    size_t size;
};

Queue* queue_create(size_t elem_size) {
    if (elem_size == 0) {
        return NULL;
    }

    Queue *queue = malloc(sizeof(Queue));
    if (queue == NULL) {
        return NULL;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->elem_size = elem_size;
    queue->size = 0;

    return queue;
}

int queue_push(Queue *queue, const void *value) {
    if (queue == NULL || value == NULL) {
        return 0;
    }

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return 0;
    }

    new_node->data = malloc(queue->elem_size);
    if (new_node->data == NULL) {
        free(new_node);
        return 0;
    }

    memcpy(new_node->data, value, queue->elem_size);
    new_node->next = NULL;

    if (queue->rear == NULL) {
        queue->front = new_node;
        queue->rear = new_node;
    } else {
        queue->rear->next = new_node;
        queue->rear = new_node;
    }

    queue->size++;

    return 1;
}

int queue_pop(Queue *queue, void *out) {
    if (queue == NULL || out == NULL || queue->front == NULL) {
        return 0;
    }

    Node *temp = queue->front;

    memcpy(out, temp->data, queue->elem_size);

    queue->front = queue->front->next;

    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp->data);
    free(temp);

    queue->size--;

    return 1;
}

int queue_peek(const Queue *queue, void *out) {
    if (queue == NULL || out == NULL || queue->front == NULL) {
        return 0;
    }

    memcpy(out, queue->front->data, queue->elem_size);

    return 1;
}

int queue_back(const Queue *queue, void *out) {
    if (queue == NULL || out == NULL || queue->rear == NULL) {
        return 0;
    }
    memcpy(out, queue->rear->data, queue->elem_size);
    return 1;
}

int queue_is_empty(const Queue *queue) {
    return queue == NULL || queue->size == 0;
}

size_t queue_size(const Queue *queue) {
    if (queue == NULL) {
        return 0;
    }

    return queue->size;
}

void queue_free(Queue *queue) {
    if (queue == NULL) {
        return;
    }

    Node *current = queue->front;

    while (current != NULL) {
        Node *temp = current;
        current = current->next;

        free(temp->data);
        free(temp);
    }

    free(queue);
}
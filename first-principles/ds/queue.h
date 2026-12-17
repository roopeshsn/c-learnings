#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>   // for size_t

typedef struct Queue Queue;

/*
    Creates a queue that stores elements of size elem_size.

    Example:
        Queue *q = queue_create(sizeof(int));
*/
Queue* queue_create(size_t elem_size);

/*
    Push/enqueue one element into the queue.

    value must point to the data you want to copy into the queue.

    Returns:
        1 on success
        0 on failure
*/
int queue_push(Queue *queue, const void *value);

/*
    Pop/dequeue one element from the queue.

    The removed value is copied into out.

    Returns:
        1 on success
        0 if queue is empty or invalid
*/
int queue_pop(Queue *queue, void *out);

/*
    Reads the front element without removing it.

    The value is copied into out.

    Returns:
        1 on success
        0 if queue is empty or invalid
*/
int queue_peek(const Queue *queue, void *out);

/*
    Reads the rear element without removing it.

    The value is copied into out.

    Returns:
        1 on success
        0 if queue is empty or invalid
*/
int queue_back(const Queue *queue, void *out);

/*
    Returns 1 if queue is empty, otherwise 0.
*/
int queue_is_empty(const Queue *queue);

/*
    Returns the number of elements in the queue.
*/
size_t queue_size(const Queue *queue);

/*
    Frees the queue and all internal nodes.
*/
void queue_free(Queue *queue);

#endif
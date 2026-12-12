#include<stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

Node* create_node(int val) {
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    new_node->value = val;
    new_node->next = NULL;
    return new_node;
}

typedef struct {
    Node *head;
    Node *tail;
} Queue;

Queue* create_queue() {
    Queue *queue = malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
}

// void insert(Node **head, int val) {
//     Node *new_node = create_node(val);
//     if (*head == NULL) {
//         *head = new_node;
//         return;
//     }
//     Node *current = *head;
//     while(current->next != NULL) {
//         current = current->next;
//     }
//     current->next = new_node;
// }

int is_empty(Queue *queue){
    return queue->head == NULL;
}

void enqueue(Queue *queue, int val) {
    Node *new_node = create_node(val);
    if(queue->head == NULL && queue->tail == NULL) {
        queue->head = new_node;
        queue->tail = new_node;
        return;
    }
    queue->tail->next = new_node;
    queue->tail = new_node;
    return;
}

int dequeue(Queue *queue) {
    if (is_empty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    Node *temp =  queue->head;
    int value = temp->value;
    queue->head = queue->head->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    return value;
}

void print(Node **head) {
    Node *current = *head;
    while(current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

void free_list(Node **head) {
    Node *current = *head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

Node* reverse(Node **head) {
    if(*head == NULL) {
        return *head;
    }
    if((*head)->next == NULL) {
        return *head;
    }
    Node *pre_node = NULL;
    Node *current_node = *head;
    while(current_node != NULL) {
        Node *next_node = current_node->next;
        current_node->next = pre_node;
        pre_node = current_node;
        current_node = next_node;
    }
    *head = pre_node;
    return *head;
}

int main() {
    Queue *queue = create_queue();
    enqueue(queue, 10);
    enqueue(queue, 20);
    enqueue(queue, 30);
    print(&queue->head);
}
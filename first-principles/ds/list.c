#include<stdio.h>
#include <string.h>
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

void insert(Node **head, int val) {
    Node *new_node = create_node(val);
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    Node *current = *head;
    while(current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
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

Node* merge_two_sorted_lists_1(Node *head1, Node *head2) {
    Node *temp1 = head1;
    Node *temp2 = head2;
    Node dummy;
    Node *temp = &dummy;
    dummy.next = NULL;
 
    while(temp1 != NULL && temp2 != NULL) {
        if(temp1->value <= temp2->value) {
            temp->next = temp1;
            // temp = temp1;
            temp1 = temp1->next;
        } else {
            temp->next = temp2;
            // temp = temp2;
            temp2 = temp2->next;
        }
        temp = temp->next;
    }

    if(temp1 != NULL) {
        temp->next = temp1;
    } else {
        temp->next = temp2;
    }

    return dummy.next;
}

Node* merge_two_sorted_lists_2(Node *head1, Node *head2) {
    Node *temp1 = head1;
    Node *temp2 = head2;
    Node *head3 = create_node(-1);
    Node *temp = head3;
 
    while(temp1 != NULL && temp2 != NULL) {
        if(temp1->value <= temp2->value) {
            temp->next = create_node(temp1->value);
            temp1 = temp1->next;
        } else {
            temp->next = create_node(temp2->value);
            temp2 = temp2->next;
        }
        temp = temp->next;
    }

    while(temp1 != NULL) {
        temp->next = create_node(temp1->value);
        temp = temp->next;
        temp1 = temp1->next;
    } 
    while(temp2 != NULL) {
        temp->next = create_node(temp2->value);
        temp = temp->next;
        temp2 = temp2->next;
    }

    return head3->next;
}

Node* add_two_numbers(Node *head1, Node *head2) {
    Node *temp1 = head1;
    Node *temp2 = head2;

    Node *head3 = create_node(-1);
    Node *temp = head3;

    int carry = 0;
    while(temp1 != NULL || temp2 != NULL) {
        int sum = 0 + carry;
        
        if(temp1 != NULL) {
            sum += temp1->value;
            temp1 = temp1->next;
        }

        if(temp2 != NULL) {
            sum += temp2->value;
            temp2 = temp2->next;
        }

        carry = sum / 10;
        sum = sum % 10;
        temp->next = create_node(sum);
        temp = temp->next;
    }

    if(carry) {
        temp->next = create_node(1);
    }

    return head3->next;
}

int find_middle_idx(Node *head) {
    Node *slow = head;
    Node *fast = head;
    int idx = 0;
    while(fast != NULL && fast->next != NULL) {
       slow = slow->next;
       idx++;
       fast = fast->next->next;
    }
    printf("middle idx: %d\n", idx);
    return slow->value;
}

int main() {
    Node *head1 = NULL;
    insert(&head1, 2);
    insert(&head1, 4);
    insert(&head1, 8);
    insert(&head1, 10);
    print(&head1);
    // reverse(&head1);

    Node *head2 = NULL;
    insert(&head2, 1);
    insert(&head2, 3);
    insert(&head2, 3);
    insert(&head2, 6);
    insert(&head2, 11);
    insert(&head2, 14);
    print(&head2);

    Node *head3 = merge_two_sorted_lists_2(head1, head2);
    print(&head3);
    free_list(&head1);
    free_list(&head2);
    free_list(&head3);

    Node *head4 = NULL;
    insert(&head4, 4);
    insert(&head4, 9);
    insert(&head4, 9);
    insert(&head4, 5);
    insert(&head4, 9);
    print(&head4);

     Node *head5 = NULL;
    insert(&head5, 1);
    insert(&head5, 9);
    insert(&head5, 7);
    print(&head5);

    Node *head6 = add_two_numbers(head4, head5);
    print(&head6);

    // middle idx
    int mid = find_middle_idx(head6);
    printf("mid value: %d\n", mid);

    free_list(&head4);
    free_list(&head5);
    free_list(&head6);

    // Node *head3 = merge_two_sorted_lists_1(head1, head2);
    // print(&head3);
    // head1 = NULL;
    // head2 = NULL;
    // free_list(&head3);
}
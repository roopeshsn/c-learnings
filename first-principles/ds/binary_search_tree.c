#include<stdio.h>
#include<stdlib.h>

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *root;
} BinarySearchTree;

Node* create_node(int val) {
    Node *new_node = malloc(sizeof(Node));
    if(new_node == NULL) {
        return NULL;
    }
    new_node->value = val;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

BinarySearchTree* create_binary_tree(int val) {
    BinarySearchTree *tree = malloc(sizeof(BinarySearchTree));
    if(tree == NULL) {
        return NULL;
    }
    tree->root = create_node(val);
    if (tree->root == NULL) {
        free(tree);
        return NULL;
    }
    return tree;
}

void insert(BinarySearchTree *tree, int val) {
    Node *current = tree->root;
    while(current != NULL) {
        if(current->value < val) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    Node *new_node = create_node(val);
    if(val > current->value) {
        current->left = new_node;
    } else {
        current->right = new_node;
    }
    return;
}

int insert(BinarySearchTree *tree, int val) {
    if (tree == NULL) {
        return 0;
    }

    Node **current = &tree->root;

    while (*current != NULL) {
        if (val < (*current)->value) {
            current = &(*current)->left;
        } else if (val > (*current)->value) {
            current = &(*current)->right;
        } else {
            // Duplicate value. Do nothing.
            return 1;
        }
    }

    *current = create_node(val);
    return *current != NULL;
}

int main() {
    BinarySearchTree *tree = create_binary_tree(10);
    if (tree == NULL) {
        printf("Tree creation failed\n");
        return 1;
    }

    printf("Root value: %d\n", tree->root->value);

    insert(tree, 21);

    free(tree->root);
    free(tree);
}
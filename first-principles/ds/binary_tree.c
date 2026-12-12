#include<stdio.h>
#include<stdlib.h>

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *root;
} BinaryTree;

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

BinaryTree* create_binary_tree(int val) {
    BinaryTree *tree = malloc(sizeof(BinaryTree));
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

int insert_left(Node *parent, int val) {
    if (parent == NULL) {
        return 0;
    }
    if (parent->left != NULL) {
        return 0;
    }
    parent->left = create_node(val);
    if (parent->left == NULL) {
        return 0;
    }
    return 1;
}

int insert_right(Node *parent, int val) {
    if (parent == NULL) {
        return 0;
    }
    if (parent->right != NULL) {
        return 0;
    }
    parent->right = create_node(val);
    if (parent->right == NULL) {
        return 0;
    }
    return 1;
}

Node* build_tree_from_array(int arr[], int size, int index) {
    if (index >= size) {
        return NULL;
    }
    Node *root = create_node(arr[index]);
    if (root == NULL) {
        return NULL;
    }
    root->left = build_tree_from_array(arr, size, 2 * index + 1);
    root->right = build_tree_from_array(arr, size, 2 * index + 2);
    return root;
}

void free_tree(Node *root) {
    if (root == NULL) {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void print_inorder(Node *root) {
    if (root == NULL) {
        return;
    }

    print_inorder(root->left);
    printf("%d ", root->value);
    print_inorder(root->right);
}

void print_preorder(Node *root) {
    if (root == NULL) {
        return;
    }

    printf("%d ", root->value);
    print_inorder(root->left);
    print_inorder(root->right);
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int find_height(Node *root) {
    if(root == NULL) {
        return -1;
    }
    int left = find_height(root->left);
    int right = find_height(root->right);
    return 1 + max(left, right);
}

int check_height(Node *root) {
    if (root == NULL) {
        return -1;
    }

    int left = check_height(root->left);
    if (left == -2) {
        return -2;
    }

    int right = check_height(root->right);
    if (right == -2) {
        return -2;
    }

    if (abs(left - right) > 1) {
        return -2;
    }

    return 1 + max(left, right);
}

int is_balanced(Node *root) {
    return check_height(root) != -2;
}

// int find_height_using_bfs(BinaryTree *tree) {
    
// }

// int find_balanced_factor(BinaryTree *tree) {

// }

// int find_diameter(BinaryTree *tree) {

// }

int main() {
    // BinaryTree *tree = create_binary_tree(10);
    // if (tree == NULL) {
    //     printf("Tree creation failed\n");
    //     return 1;
    // }
    // printf("Root value: %d\n", tree->root->value);
    // free(tree->root);
    // free(tree);

    // Build using array
    int arr[] = {10, 5, 20, 3, 7, 15, 30};
    int size = sizeof(arr) / sizeof(arr[0]);
    BinaryTree tree;
    tree.root = build_tree_from_array(arr, size, 0);
    printf("Pre-order: ");
    print_preorder(tree.root);
    printf("\n");
    printf("height: %d",find_height(tree.root));
    free_tree(tree.root);

    // BinaryTree *tree = malloc(sizeof(BinaryTree));
    // int choice = 1;

    // while(choice) {
    //     int is_left = 0;
    //     int is_right = 0;
    //     int value = -1;
    //     printf("\n");
    //     printf("Do you want to insert a node on left? ");
    //     scanf("%d", &is_left);
    //     if(!is_left) {
    //         is_right = 1;
    //     }

    //     if(is_left) {
    //         printf("Enter the value to insert in left: ");
    //     } else {
    //         printf("Enter the value to insert in right: ");
    //     }
    //     scanf("%d", &value);

    //     // say we want to insert in left
    //     Node *new_node = create_node(value);
    //     if(tree->root == NULL) {
    //         tree->root = new_node;
    //     } else {
    //         Node *current = tree->root;
    //         while(current->left != NULL) {
    //             current = current->left; 
    //         }
    //         current->left = new_node;
    //     }
    //     print_preorder(tree->root);

    //     printf("\n");
    //     printf("Do you want to insert another node? Enter 1 for yes, 0 for no: ");
    //     if (scanf("%d", &choice) != 1) {
    //         printf("Invalid input\n");
    //         break;
    //     }
    // }
    // free_tree(tree->root);
    // free(tree);
    return 0;
}

#include<stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

void print_array_using_pointers(int *arr, int n) {
    int i = 0;
    while(i < n) {
        printf("%d ", *arr++);
        // arr++;
        i++;
    }
    printf("\n");
}

void print_reverse_array_using_pointers(int *arr, int n) {
    arr = arr + n - 1;

    while(n > 0) {
        printf("%d ", *arr);
        arr--;
        n--;
    }

    printf("\n");
}

void print_addr(int *x) {
    printf("%p\n", x);
}

int main() {
    int num = 25;
    int *p = &num;

    printf("num: %d\n", num);
    printf("p: %p\n", p);
    printf("p: %p\n", &num);
    printf("p: %d\n", *p);

    printf("p: %p\n", (void*)p);
    printf("p: %p\n", (void*)&num);

    *p = 30;
    printf("p: %d\n", *p);
    printf("num: %d\n", num);

    // int nums[5] = {1,2,3,4,5};
    // printf("%d\n", nums[0]);
    // printf("%d\n", *nums);

    // printf("%d\n", *(nums + 1));
    // printf("%d\n", *(nums + 2));

    // printf("%d\n", *nums+1);
    // printf("%d\n", *nums+2);

    // int *q;
    // *q = 10; // Very dangerous
    // printf("q: %d\n", *q);

    // char str[] = "Hello";
    // char *r = str;

    // printf("%c\n", *r);
    // printf("%c\n", *(r + 1));
    // printf("%s\n", r + 2);

    // print array 
    int nums1[5] = {1,2,3,4,5};
    print_array_using_pointers(nums1, 5);

    print_reverse_array_using_pointers(nums1, 5);

    int x = 25;
    printf("%p\n", &x);
    print_addr(&x);

    Node *head = malloc(sizeof(Node));
    // *head->value = 21;
    // *head->next = NULL;

    (*head).value = 21;
    (*head).next = NULL;
    printf("%d\n", head->value);

    // just understanding pointers
    int n1 = 20;
    int *p1 = &n1;
    printf("%p\n", p1);
    printf("%p\n", *(&p1));
    printf("%d\n", *p1);

    int *numbers = malloc(sizeof(int) * 10);
    int **super_numbers = &numbers;
    *super_numbers[0] = 1;
    *super_numbers[1] = 2;

    printf("%d\n", *super_numbers[0]);
    printf("%d\n", *super_numbers[1]);
}
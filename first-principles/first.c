#include<stdio.h>
#include <string.h>

#define PI 22/7

void print_array(int arr[], int size) {
    printf("\n");
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
        if(i == size-1) {
            printf("\n");
        }
    }
}

void copy_array_using_pointers(int *src, int *dst, int size) {
    for (size_t i = 0; i < size; i++) {
        *dst++ = *src++;
    }
}

// calculate_array_size(int arr[]) function won't work as expected as arr[] will be pointer to the first element
// int calculate_array_size(int arr[]) {
//     return sizeof(arr) / sizeof(arr[0]); 
// }
// """
// r.saravanan@K3MQ4XC0XG c-learnings % gcc 1-first-principles/first.c -o 1-first-principles/first
// 1-first-principles/first.c:16:18: warning: sizeof on array function parameter will return size of 'int *' instead of 'int[]' [-Wsizeof-array-argument]
//    16 |     return sizeof(arr) / sizeof(arr[0]); 
//       |                  ^
// 1-first-principles/first.c:15:30: note: declared here
//    15 | int calculate_array_size(int arr[]) {
//       |                              ^
// 1-first-principles/first.c:16:24: warning: 'sizeof (arr)' will return the size of the pointer, not the array itself [-Wsizeof-pointer-div]
//    16 |     return sizeof(arr) / sizeof(arr[0]); 
//       |            ~~~~~~~~~~~ ^
// 1-first-principles/first.c:15:30: note: pointer 'arr' declared here
//    15 | int calculate_array_size(int arr[]) {
//       |                              ^
// 2 warnings generated.
// """

int main() {
    printf("hello world!\n");

    printf("sum of %d and %d is: %d\n", 10, 5, 10+5);
    printf("sum of %f and %f is: %f\n", 10.0f, 5.0f, 10.0f+5.0f);
    printf("sum of %f and %d is: %f\n", 10.0f, 5, 10.0f+5);

    float c  = 10.3;
    float d = 5.6;
    int e;
    float f;

    e = c + d;
    f = c + d;
    printf("sum of %f and %f is: %d\n", c, d, e);
    printf("sum of %f and %f is: %f\n", c, d, f);

    int a = 10;
    int b = 5;
    printf("sum of %d and %d is: %d\n", a, b, a+b);

    printf("hello, %s\n", "roopesh");

    // type conversion
    printf("char %c to integer conversion is: %d\n", 'a', (int)'a');
    printf("char %c to integer conversion is: %d\n", 'b', (int)'b');

    // swap values of two variables
    // say 10 to b and 5 to a
    printf("value of a is %d and b is %d\n", a, b);
    int temp = a;
    a = b;
    b = temp;
    printf("value of a is %d and b is %d\n", a, b);

    // swap values of two variables
    // say 10 to b and 5 to a
    a = 10, b = 5;
    printf("value of a is %d and b is %d\n", a, b);
    a = a + b; // 10 + 5 = 15
    b = a - b;
    a = a - b;
    printf("value of a is %d and b is %d\n", a, b);

    // swap values of two variables
    // say 10 to b and 5 to a
    a = 10, b = 5;
    printf("value of a is %d and b is %d\n", a, b);
    // ^ - XOR Bitwise operator
    a = a ^ b; // 10 ^ 5 = 15
    printf("value of %c is: %d\n", 'a', a);
    b = a ^ b;
    printf("value of %c is: %d\n", 'b', b);
    a = a ^ b;
    printf("value of %c is: %d\n", 'a', a);
    printf("value of a is %d and b is %d\n", a, b);

    printf("PI: %f\n", (float)PI);

    // getting input
    // int in;
    // in = getchar();
    // while(in != EOF) {
    //     putchar(in);
    //     in = getchar();
    // }
    // putchar(in);
    // putchar('\n');

    // character counting
    // int in;
    // int counter = 0;
    // in = getchar();
    // while(in != EOF) {
    //     putchar(in);
    //     putchar('\n');
    //     ++counter; // or counter += 1
    //     printf("counter: %d\n", counter);
    //     in = getchar();
    // }
    // printf("counter: %d\n", counter);

    int nums[] = {1,2,3,4,5};
    for(int i = 0; i < 10; i++) {
        printf("%d ", nums[i]);
        if(i == 9) {
            printf("\n");
        }
    }

    // copy array - copy nums to nums_copy
    int size = sizeof(nums) / sizeof(nums[0]); 
    printf("size of nums is: %d", size);
    int nums_copy[size];
    for(int i = 0; i < size; i++) {
        nums_copy[i] = nums[i];
    }
    print_array(nums, size);
    print_array(nums_copy, size);

    // using memcpy
    int nums_copy_1[5];
    memcpy(nums_copy_1, nums, sizeof(nums));
    print_array(nums_copy_1, 5);

    // using pointers
    int nums_copy_2[5];
    copy_array_using_pointers(nums, nums_copy_2, 5);
    print_array(nums_copy, size);

    // insert at a specific index
    int numbers[10] = {1,2,3,4,5};
    print_array(numbers, 10);
    int numbers_size = 10;
    int element_to_insert = 10;
    int index_of_element_to_insert = 2;
    // 1,2,3,_,_
    // 1,10,2,3,_
    // 1,2,2,_,_
    // 1,2,2,3,_
    for(int i = numbers_size; i > index_of_element_to_insert; i--) {
        numbers[i] = numbers[i-1];
    }
    numbers[index_of_element_to_insert] =  element_to_insert;
    print_array(numbers, 10);

    return 0;
}
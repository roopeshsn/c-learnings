#include <stdio.h>

// lower bound idx is nothing but arr[mid] >= x
// if we find a value which is arr[mid] >= x then we will update it and moves towards left to see possible the immediate value of x
int lower_bound(int arr[], int x, int n) {
    int low = 0;
    int high = n -1;
    int mid;
    int res = -1;
    while(low <= high) {
        mid = low + (high - low) / 2;
        if(arr[mid] >= x) {
            res = mid;
            high = mid - 1;
        } else if(arr[mid] < x) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return res;
}

// upper bound idx is nothing but arr[mid] >= x
int upper_bound(int arr[], int x, int n) {
    int low = 0;
    int high = n -1;
    int mid;
    int res = -1;
    while(low <= high) {
        mid = low + (high - low) / 2;
        if(arr[mid] > x) {
            res = mid;
            high = mid - 1;
        } else{
            low = mid + 1;
        }
    }
    return res;
}

typedef struct {
    int first;
    int second;
} Pair;

Pair first_and_last_position(int *arr, int n, int target) {
    int first = lower_bound(arr, target, n);
    int second = -1;
    if(first != -1) {
        second = upper_bound(arr, target, n);
    }
    Pair res = {first, second};
    return res;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

int main() {
    int arr[] = {1,2,4,5};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, size);

    // lower bound -> arr[mid] >= x
    // upper bound -> arr[mid] > x
    // if arr is [1,2,4,5]
    // lower bound of 3 is idx 2 
    // upper bound of 5 is idx 4 

    int x = 4;
    int idx = lower_bound(arr, x, size);
    printf("x: %d, lower bound idx: %d\n", x, idx);

    idx = upper_bound(arr, x, size);
    printf("x: %d, upper bound idx: %d\n", x, idx);

    // first and last occurence
    int nums[] = {3,3,5,5,7,7,7,7,8,8,11,11,14,14,14};
    int numsSize = sizeof(nums) / sizeof(nums[0]);
    int target = 7;
    Pair res = first_and_last_position(nums, numsSize, target);
    printf("first: %d, second: %d\n", res.first, res.second);

    return 0;
}
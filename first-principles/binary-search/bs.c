#include <stdio.h>

int binary_search(int arr[], int target, int n) {
    int low = 0;
    int high = n -1;
    int mid;
    while(low <= high) {
         // mid = (low + high) / 2;
        mid = low + (high - low) / 2;
        if(arr[mid] == target) {
            return mid;
        } else if(arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int binary_search_recursive(int arr[], int target, int low, int high) {
    if(low > high) {
        return -1;
    }
    int mid = low + (high - low) / 2;
    if(arr[mid] == target) {
        return mid;
    } else if(arr[mid] > target) {
        return binary_search_recursive(arr, target, low, mid-1);
    } else {
        return binary_search_recursive(arr, target, mid+1, high);
    }
}


void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

int main() {
    int arr[] = {1,2,3,4,5};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, size);

    int target = 2;
    int idx = binary_search(arr, target, size);
    printf("target: %d, idx: %d\n", target, idx);

    int idx2 = binary_search_recursive(arr, target, 0, size-1);
    printf("target: %d, idx: %d\n", target, idx2);

    return 0;
}
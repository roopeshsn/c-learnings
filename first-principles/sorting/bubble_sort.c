#include<stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int *nums, int n) {
    for(int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for(int j = 0; j < n - i - 1; j++) {
            if(nums[j] > nums[j + 1]) {
                swap(&nums[j], &nums[j + 1]);
                swapped = 1;
            }
        }
        if(!swapped) {
            break;
        }
    }
}

void print_array(int *nums, int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");
}

int main() {
    int nums[5] = {2, 4, 1, 5, 3};
    print_array(nums, 5);
    bubble_sort(nums, 5);
    print_array(nums, 5);
}
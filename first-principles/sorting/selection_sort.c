#include<stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selection_sort(int *nums, int n) {
    for(int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for(int j = i; j <= n-1; j++) {
            if(nums[j] < nums[min_idx]) {
                min_idx = j;
            }
        }
        // swap
        swap(&nums[i], &nums[min_idx]);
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
    selection_sort(nums, 5);
    print_array(nums, 5);
}
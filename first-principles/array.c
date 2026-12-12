#include<stdio.h>
#include <string.h>

void add_two_numbers_using_pointers(int *a, int *b, int *sum) {
    // Dangling pointer issue
    // int sum = *a + *b;
    // return &sum;

    *sum =  *a + *b;
}

// Maximum subarray sum - brute-force
int maximum_subarray_sum_brute_force(int *nums, int numsSize) {
    if (numsSize <= 0) {
        return 0;
    }
    int max = nums[0];
    for(int i = 0; i < numsSize; i++) {
        for(int j = i; j < numsSize; j++) {
            if(i == 0 && j == numsSize - 1) {
                continue;
            }
            int sum = 0;
            for(int k = i; k <= j; k++) {
                sum += nums[k];
            }
            if(sum > max) {
                max = sum;
            }
        }
    }
    return max;
}

// Maximum subarray sum - better approach - two pointers
int maximum_subarray_sum_better(int *nums, int numsSize) {
    if (numsSize <= 0) {
        return 0;
    }
    int max = nums[0];
    for(int i = 0; i < numsSize; i++) {
        int sum = 0;
        for(int j = i; j < numsSize; j++) {
            if(i == 0 && j == numsSize - 1) {
                continue;
            }
            sum += nums[j];
            if(sum > max) {
                max = sum;
            }
        }
    }
    return max;
}

// Maximum subarray sum - optimal approach - kadane's algorithm
int maximum_subarray_sum_optimal(int *nums, int numsSize) {
    if (numsSize <= 0) {
        return 0;
    }
    int max = nums[0];
    int sum = nums[0];
    int current_start = 0;
    int start = 0;
    int end = 0;
    for(int i = 0; i < numsSize; i++) {
        if(sum + nums[i] > nums[i]) {
            sum += nums[i];
        } else {
            sum = nums[i];
            current_start = i;
        }

        if (sum > max) {
            max = sum;
            start = current_start;
            end = i;
        }
    }
    printf("start: %d\n", start);
    printf("end: %d\n", end);
    return max;
}

// Rotate array
// For example: [1,2,3,4,5,6,7] and if k = 3
// then k = 1: [7,1,2,3,4,5,6]
// then k = 2: [6,7,1,2,3,4,5]
// then k = 3: [5,6,7,1,2,3,4]
// so we were moving every element one place
void rotate_array_one_time(int *nums, int n) {
    // for (int i = n - 1; i > 0; i--) {
    //     nums[i] = nums[i - 1];
    // }
    
    int prev = nums[0];
    int last = nums[n-1];
    for (int i = 1; i < n; i++) {
        int current = nums[i];
        nums[i] = prev;
        prev = current;
    }
    
    nums[0] = last;
}

void rotate_array_by_k_times(int *nums, int n, int k) {
    for(int j = 0; j < k; j++) {
        int prev = nums[0];
        int last = nums[n-1];
        for (int i = 1; i < n; i++) {
            int current = nums[i];
            nums[i] = prev;
            prev = current;
        }
        nums[0] = last;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

int main() {
    // int a = 10;
    // int *a_p = &a;
    // int b = 20;
    // int *b_p = &b;
    // int *sum; 
    // add_two_numbers_using_pointers(a_p, b_p, sum);
    // printf("%d\n", *sum);

    int nums[9] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int numsSize = 9;
    printf("Max sum: %d\n", maximum_subarray_sum_brute_force(nums, numsSize));

    printf("Max sum: %d\n", maximum_subarray_sum_optimal(nums, numsSize));

    int nums1[] = {1,2,3,4,5,6,7};
    printArray(nums1, 7);
    // rotate_array_one_time(nums1, 7);
    // printArray(nums1, 7);
    // rotate_array_one_time(nums1, 7);
    // printArray(nums1, 7);
    // rotate_array_one_time(nums1, 7);
    // printArray(nums1, 7);

    rotate_array_by_k_times(nums1, 7, 3);
    printArray(nums1, 7);
}
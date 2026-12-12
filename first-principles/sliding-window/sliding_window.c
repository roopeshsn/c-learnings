#include<stdio.h>
#include<limits.h>
#include<stdlib.h>
#include "../ds/set.h"
#include<string.h>

// Sum of Every Window of Size 3
void sum_of_size_three(int *nums, int n) {
    int k = 3;
    int window_sum = 0;
    int left = 0;

    for(int right = 0; right < n; right++) {
        window_sum += nums[right];
        if (right - left + 1 == k) {
            printf("%d\n", window_sum);
            window_sum -= nums[left];
            left += 1;
        }
    }
}

// Divide the array into subarrays of size d and count if they are equal to k
int subarray_division_sum(int *nums, int n, int k, int d) {
    int count = 0;
    int window_sum = 0;
    int left = 0;
    for(int right = 0; right < n; right++) {
        window_sum += nums[right];
        if(right - left + 1 == d) {
            if(window_sum == k) {
                count += 1;
            }
            window_sum -= nums[left];
            left++;
        }
    }
    return count;
}

// Maximum Sum Subarray of Size K
int maximum_sum_subarray(int *nums, int n, int k) {
    int max = nums[0];
    int window_sum = 0;
    int left = 0;

    for(int right = 0; right < n; right++) {
        window_sum += nums[right];
        if (right - left + 1 == k) {
            if(window_sum > max) {
                max = window_sum;
            }
            window_sum -= nums[left];
            left += 1;
        }
    }

    return max;
}

// Contains Duplicate II
// int contains_duplicate(int *arr, int n) {

// }

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);

    printf("\n");
}

void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Sliding window maximum - brute-force
void sliding_window_maximum(int *arr, int n, int k) {
    int res_size = n-k+1;
    int res[res_size];
    for(int i = 0; i < n - k + 1; i++) {
        int max = arr[i];
        for(int j = i; j < i+k; j++) {
            if(arr[j] > max) {
                max = arr[j];
            }
        }
        res[i] = max;
    }
    printArray(res, res_size);
}

// Sliding window maximum - brute-force
void sliding_window_maximum_optimized(int *nums, int n, int k) {
    int res_size = n-k+1;
    int res[res_size];

    int left = 0;
    int max = nums[0];

    for(int right = 0; right < n; right++) {
        // window_sum += nums[right];
        if (nums[right] > max) {
            max = nums[right];
        }
        if (right - left + 1 == k) {
            res[left] = max;
            left += 1;
            max = nums[left];
        }
    }

    printArray(res, res_size);
}

// Find Averages of Sub Arrays
int* find_averages_of_sub_arrays(int *nums, int n, int k) {
    int window_sum = 0;
    int res_len = n-k+1;
    int *res = malloc(res_len * sizeof(int));
    int start = 0;
    for(int i = 0; i < n - k + 1; i++) {
        window_sum += nums[i];
        if(i == k - 1) {
            res[start] = window_sum / 5;
            window_sum -= nums[start];
            start++;
        }
    }
    print_array(res, res_len);
    return res;
}

// Smallest Subarray with a given sum
int smallest_subarray_with_given_sum(int *nums, int n, int k) {
    int start = 0;
    int window_sum = 0;
    int min_len = INT_MAX;

    for (int end = 0; end < n; end++) {
        window_sum += nums[end];

        while (window_sum >= k) {
            int current_len = end - start + 1;

            if (current_len < min_len) {
                min_len = current_len;
            }

            window_sum -= nums[start];
            start++;
        }
    }

    if (min_len == INT_MAX) {
        return 0;
    }

    return min_len;
}

// Longest Substring without repeating Characters
// int longest_substring_without_repeating_characters(char *str, int n) {
//     int start = 0;
//     int max = 0;
//     IntSet *set = set_init(256);
//     for(int end = 0; end < n; end++) {
//         while(set_contains(set, str[end])) {
//             // remove character before the dup
//             set_remove(set, str[start]);
//             start++;
//         }
//         set_insert(set, str[end]);
//         if(end - start + 1 > max) {
//             max = end - start + 1;
//         }
//     }
//     return max;
// }

int longest_substring_without_repeating_characters(char *str) {
    int n = strlen(str);
    if (str == NULL || n <= 0) {
        return 0;
    }

    int start = 0;
    int max = 0;

    IntSet *set = set_init(256);

    for (int end = 0; end < n; end++) {
        unsigned char c = (unsigned char)str[end];

        while (set_contains(set, c)) {
            set_remove(set, (unsigned char)str[start]);
            start++;
        }

        set_insert(set, c);

        int len = end - start + 1;
        if (len > max) {
            max = len;
        }
    }

    set_free(set);
    return max;
}

// Longest Substring with K Distinct Characters
// int longest_substring_with_k_distinct_characters(char *str, int n, int k) {
//     int start = 0;
//     int max = INT_MIN;
//     IntSet *set = set_init(100);
//     for(int end = 0; end < n; end++) {
//         char ch = str[end];
//         if(set_contains(set, ch)) {
//             // move start to end
//             start = end;
//         }
//         set_insert(set, str[end]);
//     }
//     return 1;
// }

int main() {
    int nums[5] = {1,2,1,3,2};
    int res = subarray_division_sum(nums, 5, 3, 2);
    printf("%d\n", res);

    int nums1[8] = {4, 2, 1, 7, 8, 1, 2, 8}; 
    sum_of_size_three(nums1, 8);

    int nums2[6] = {2, 1, 5, 1, 3, 2}; 
    res = maximum_sum_subarray(nums2, 6, 3);
    printf("%d\n", res);

    int nums3[8] = {1,3,-1,-3,5,3,6,7};
    sliding_window_maximum(nums3, 8, 3);
    sliding_window_maximum_optimized(nums3, 8, 3);

    int nums4[3] = {3,1,2};
    sliding_window_maximum_optimized(nums3, 3, 2);

    int nums5[9] = {1, 3, 2, 6, -1, 4, 1, 8, 2};
    int *nums5_res = find_averages_of_sub_arrays(nums5, 9, 5);

    // smallest subarray with given sum
    int nums6[6] = {2, 1, 5, 2, 3, 2};
    printf("%d\n", smallest_subarray_with_given_sum(nums6, 6, 7));

    // longest_substring_without_repeating_characters
    char str[] = "araaci";
    printf("%d\n",longest_substring_without_repeating_characters(str));

    // Longest Substring with K Distinct Characters
    // longest_substring_with_k_distinct_characters(str, 6);
}
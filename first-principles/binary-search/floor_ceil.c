#include<stdio.h>

// floor function returns the greatest integer less than or equal to x
int floorx(int *nums, int n, int target) {
    int res = -1;

    int start = 0;
    int end = n - 1;
    int mid;

    while(start <= end) {
        mid = (start + end) / 2;

        if(nums[mid] == target) {
            return mid;
        } else if(nums[mid] > target) {
            end = mid - 1;
        } else {
            res = mid;
            start = mid + 1;
        }
    }

    return res;
}

int main() {
    int nums[] = {1,3,5,9,12};
    int target = 10;
    int n = 5;
    int res = floorx(nums, n, target);
    printf("floor of %d: %d\n", target, res);
}
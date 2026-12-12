#include<stdio.h>
#include<stdbool.h>
#include<math.h>
#include <limits.h>

#define PI 22/7
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

float calculate_x_percent_of_something(float part, float whole) {
    return (part/whole)*100;
}

float calculate_part(float percent, float whole) {
    return (percent/100)*whole;
}

int reverse_number(int num) {
    int reverse = 0;
    while(num > 0) {
        int digit = num % 10; // gives last digit
        reverse *= 10;
        reverse += digit;
        num /= 10;
    }
    return reverse;
}

bool is_armstrong_number(int num) {
    // for example: 153 => 1^3 + 5^3 + 3^3 which is the same number 153
    int n = num;
    int sum = 0;
    while(num > 0) {
        int rem = num % 10; // to get last digit
        sum += rem * rem * rem;
        num = num / 10;
    }
    if(sum == n) {
        return true;
    }
    return false;
}

bool is_prime(int num) {
    if (num <= 1) {
        return false;
    }
    // Optional: Loop only up to the square root of n for efficiency (i <= sqrt(num))
    for(int i = 2; i*i < num; i++) {
        if(num % i == 0) {
            return false;
        }
    }
    return true;
}

void sieve_of_eratosthenes(int num) {
    if (num < 2) {
        return;
    }
    int prime[num + 1];
    prime[0] = 0;
    prime[1] = 0;
    for(int i = 2; i <= num; i++) {
        prime[i] = 1;
    }

    for(int i = 2; i * i <= num; i++) {
        for(int j = i * i; j <= num; j += i) {
            prime[j] = 0;
        }
    }

    for(int i = 2; i <= num; i++) {
        if(prime[i] == 1) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

int count_primes(int l, int r) {
    return 1;
}

int factorial(int num) {
    int product = 1;
    for(int i = num; i > 0; i--) {
        product *= i;
    }
    return product;
}

void factors(int num) {
    for(int i = 1; i <= num / i; i++) {
        if(num % i == 0) {
            printf("%d ", i);
           if (i != num / i) {
                printf("%d ", num / i);
            }
        }
    }
    printf("\n");
}

// Count Digit 1 Occurrences Variants
// Write a C program to count the total number of digits 1 appearing in all positive integers less than or equal to a given integer n.
// int count_digit_one(int num) {
//     for(int i = 1; i <= num; i++) {
        
//     }
// }

// bool list_primes(int num) {
//     for(int i = 1; i < num; i++) {
//         if(i % num)
//     }
// }

int min(int *nums, int n) {
    // int min = nums[0];
    int min = INT_MAX;
    for(int i = 0; i < n; i++) {
        if(nums[i] < min) {
            min = nums[i];
        }
    }
    return min;
}

int max(int *nums, int n) {
    // int max = nums[0];
    int max = INT_MIN;
    for(int i = 0; i < n; i++) {
        if(nums[i] > max) {
            max = nums[i];
        }
    }
    return max;
}

int main() {
    // what percentage is 25 of 100?
    float x = calculate_x_percent_of_something(25, 100);
    printf("%f\n", x);
    float y = calculate_part(9, 100);
    printf("%f\n", y);

    // reverse number
    int num = 10210;
    printf("Reverse of %d is %d\n", num, reverse_number(num));

    // armstrong number
    printf("%d\n", is_armstrong_number(153));

    // factorial
    printf("%d\n", factorial(3));

    // factors
    factors(32);

    // sieve_of_eratosthenes
    sieve_of_eratosthenes(100);
    // sieve_of_eratosthenes(1000000);

    // min and max
    int nums[5] = {1,2,3,4,5};
    printf("min: %d\n", min(nums, 5));
    printf("max: %d\n", max(nums, 5));
    printf("int min: %d, int max: %d\n", INT_MIN, INT_MAX);

    return 0;
}
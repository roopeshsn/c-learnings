#include<stdio.h>
#include<stdlib.h>

int get_nth_bit_of_a_number(int num) {
    return 1;
}

// void add_binary_numbers(char num1[], char num2[], int size) {
//     // if num1 is 01 and num2 is 10 then the sum is 11
//     // if num1 is 01 and num2 is 11 then the sum is 100
//     char sum[size];
//     int internal_sum = 0;
//     int carry = 0;
//     for(int i = size - 1; i > 0; i--) {
//         internal_sum = carry;
//         internal_sum = num1[i] + num2[i];
//         carry = internal_sum/2;
//     }
//     printf("%s\n", sum);
// }

void add_binary_numbers(char num1[], char num2[], int size) {
    // if num1 is 01 and num2 is 10 then the sum is 11
    // if num1 is 01 and num2 is 11 then the sum is 100
    char sum[size + 2];
    int carry = 0;
    int k = size + 1;
    sum[k] = '\0';

    for (int i = size - 1; i >= 0; i--) {
        int s = carry + (num1[i] - '0') + (num2[i] - '0');
        sum[--k] = (s % 2) + '0';
        carry = s / 2;
    }
    if (carry) sum[--k] = '1';

    printf("%s\n", sum + k);
}   

// Left-shift - <<
// 13 << 1
// 1101 << 1
// Integer data type is 4 bytes which is,
// 00000000 00000000 00000000 00001101 
// 11010 which is 26
int left_shift(int value, int left_shift_value) {
    return value << left_shift_value;
}

// Right-shift - >>
// 13 >> 1
// 1101 >> 1
// 0110 which is 6
int right_shift(int value, int right_shift_value) {
    return value >> right_shift_value;
}

// Get nth bit from a binary number
int get_nth_bit(uint32_t bin, int n) {
    // from right to left bit 0 to bit 31
    if(n < 0 || n > 32) {
        return -1;
    }
    int bit = bin >> n & 1;
    return bit;
}

void swap_two_numbers_without_third_variable(int *a, int *b) {
    *a = *a ^ *b;
    *b = *a ^ *b;
    *a = *a ^ *b;
}

void print_array(int arr[], int size) {
    printf("\n");
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
        if(i == size-1) {
            printf("\n");
        }
    }
}

struct ArrayWithSize {
    int nums[8];
    int size;
};

struct ArrayWithSize convert_decimal_to_binary(unsigned int num) {
    struct ArrayWithSize aws;
    aws.size = 0;

    if(num == 0) {
        aws.nums[0] = 0;
        aws.size = 1;
        return aws;
    }

    while(num > 0) {
        int rem = num % 2;
        aws.nums[aws.size] = rem;
        aws.size++;

        num = num / 2;
    }

    int start = 0;
    int end = aws.size - 1;

    while(start < end) {
        int temp = aws.nums[start];
        aws.nums[start] = aws.nums[end];
        aws.nums[end] = temp;

        start++;
        end--;
    }

    return aws;

    // // convert array to string
    // char str[i];
    // int idx = 0;
    // for (int j = 0; j < i; j++) {
    //     idx += sprintf(&str[idx], "%d", bin[j]);
    // }
}

// void count_set_bits(int num) {

// }

int main() {
    add_binary_numbers("01", "10", 2);
    int left_shifted_value = left_shift(13, 1);
    // 8 4 2 1
    // 1 1 0 1 << 1 0 1 0
    printf("%d\n", left_shifted_value);

    // swap two numbers without using third variable
    int num1 = 2;
    int num2 = 4;
    printf("num1: %d, num2: %d\n", num1, num2);
    swap_two_numbers_without_third_variable(&num1, &num2);
    printf("num1: %d, num2: %d\n", num1, num2);

    // count set bits
    struct ArrayWithSize res = convert_decimal_to_binary(13);
    print_array(res.nums, res.size);
}
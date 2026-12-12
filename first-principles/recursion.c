#include<stdio.h>

void print_nums(int num) {
    printf("%d ", num);
    if(num%20 == 0) {
        printf("\n");
    }
    print_nums(num+1);
}

int fibo_iterative(int num) {
    int num1 = 0;
    int num2 = 1;
    int num3 = 0;
    printf("%d ", num1);
    printf("%d ", num2);
    for(int i = 0; num2 < num; i++) {
        num3 = num1 + num2;
        printf("%d ", num3);
        num1 = num2;
        num2 = num3;
    }
    printf("\n");
    return num3;
}

int main() {
    // print_nums(5);
    fibo_iterative(10);
    print_nums(1);
}
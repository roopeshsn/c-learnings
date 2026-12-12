#include<stdio.h>

int main() {
    int in;
    while((in = getchar()) != EOF) {
        putchar(in);
        if(in == ' ') {
            putchar('\n');
        }
    }
    return 0;
}
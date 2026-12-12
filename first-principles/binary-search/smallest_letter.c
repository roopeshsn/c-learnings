#include <stdio.h>

char next_greatest_letter(char *letters, int lettersSize, char target) {
    int start = 0;
    int end = lettersSize - 1;
    int res = 0;  // wraparound default

    while (start <= end) {
        int mid = start + (end - start) / 2;

        if (letters[mid] > target) {
            res = mid;
            end = mid - 1;
        } else {
            start = mid + 1;
        }
    }

    return letters[res];
}

// cleaner version
char nextGreatestLetter(char *letters, int lettersSize, char target) {
    int start = 0;
    int end = lettersSize;

    while (start < end) {
        int mid = start + (end - start) / 2;

        if (letters[mid] <= target) {
            start = mid + 1;
        } else {
            end = mid;
        }
    }

    return letters[start % lettersSize];
}

int main() {
    char letters[5] = {'a', 'c', 'd', 'e', 'j'};
    int n = 5;
    char target = 'b';
    char res = next_greatest_letter(letters, n, target);
    printf("%c\n", res);
}
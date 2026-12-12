#include<stdio.h>
#include <string.h>
#include <stdbool.h>

int get_len(char string[]) {
    int size = 0;
    for(int i = 0; string[i] != '\0'; i++) {
        size += 1;
    }
    return size;
}

int substring(char string[], char substr[]) {
    int string_len = strlen(string);
    int substr_len = strlen(substr);
    if (substr_len == 0) {
        return 0;
    }
    if (substr_len > string_len) {
        return -1;
    }
    for(int i = 0; i <= string_len - substr_len; i++) {
        int j = 0;
        while(j < substr_len && string[i + j] == substr[j]) {
            j++;
        }
        if (j == substr_len) {
            return i;
        }
    }
    return -1;
}

// int is_anagram(char string1[], char string2[]) {

// }

int value(char c) {
    switch(c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0;
    }
}

void roman_to_integer(char roman[]) {
    int res = 0;
    int roman_len = strlen(roman);
    for(int i = 0; i < roman_len; i++) {
        if(value(roman[i]) < value(roman[i+1])) {
            res -= roman[i];
        } else {
            res += 0;
        }
    }
}

void count_frequency(char string[]){
    int frequency_map[26] = {0}; // 0 means a, 25 means z
    int string_len = strlen(string);
    for(int i = 0; i < string_len; i++) {
        char ch = string[i];
        int idx = (int) ch - 97;
        printf("%d\n", idx);
        if(frequency_map[idx] > 0) {
            frequency_map[idx] += 1;
        } else {
            frequency_map[idx] = 1;
        }
    }
    for(int i = 0; i < 26; i++) {
        printf("%d ", frequency_map[i]);
    }
    printf("\n");
}

void print_alphabets_using_pointer() {
    char letters[26];
    char *p = letters;
    for(int i = 0; i < 26; i++) {
        *p = i + 'A';
        p++;
    }
    p = letters;
    for(int i = 0; i < 26; i++) {
        printf("%c ", *p);
        p++;
    }
    printf("\n");
}

int find_needle_in_haystack(char *haystack, char *needle) {
    int h = strlen(haystack);
    int n = strlen(needle);
    if (n == 0) return 0;
    if (n > h) return -1;
    for(int i = 0; i < h - n + 1; i++) {
        if(haystack[i] == needle[0]) {
            int j = 1;
            while(j < n && haystack[i+j] == needle[j]) {
                j++;
            }
            if(j == n) {
                return i;
            }
        } 
    }
    return -1;
}

int repeated_string_count(char *arr, int window_size) {
    int n = strlen(arr);
    int count_of_a = 0;
    for(int i = 0; i < n; i++) {
        if(arr[i] == 'a') {
            count_of_a++;
        }
    }
    int repetition = window_size / n;
    int ans  = repetition * count_of_a;
    if(window_size % n != 0) {
        for(int i = 0; i < window_size % n; i++) {
            if(arr[i] == 'a') {
                ans += 1;
            }
        }
    }
    return ans;
}

// repeated substring pattern - https://leetcode.com/problems/repeated-substring-pattern/
int repeated_substring_pattern(char *str) {
    // 1. Iterate through all possible substrings
    // 2. Take the length of substring and see if str_len % substr_len == 0
    int n = strlen(str);
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {

        }
    }
}

int main() {
    // find length
    printf("find length:\n");
    char first_name[8] = "roopesh";
    int size = 0;
    for(int i = 0; first_name[i] != '\0'; i++) {
        size += 1;
    }
    printf("%d\n", size);
    printf("%lu\n", strlen(first_name));

    // size = 0;
    // char last_name[] = "";
    // for(int i = 0; last_name[i] != '\0'; i++) {
    //     size += 1;
    // }
    // printf("%d\n", size);

    // copy first_name to last_name
    printf("copy:\n");
    printf("first_name: ");
    for(int i = 0; first_name[i] != '\0'; i++) {
        printf("%c", first_name[i]);
    }
    printf("\n");
    char last_name[8];
    for(int i = 0; first_name[i] != '\0'; i++) {
        *(last_name+i) = *(first_name+i);
    }
    printf("last_name: ");
    int i = 0;
    for(i = 0; last_name[i] != '\0'; i++) {
        printf("%c", last_name[i]);
    }
    last_name[i] = '\0';
    printf("\n");

    // concat first_name and last_name
    printf("concat:\n");
    size = strlen(first_name) + strlen(last_name);
    printf("size of full_name: %d\n", size);
    char full_name[size];
    int idx = 0;
    for(int i = 0; i < strlen(first_name); i++) {
        full_name[idx] = first_name[i];
        idx++;
    }
    for(int i = 0; i < strlen(last_name); i++) {
        full_name[idx] = last_name[i];
        idx++;
    }
    printf("full_name: ");
    for(int i = 0; full_name[i] != '\0'; i++) {
        printf("%c", full_name[i]);
    }
    printf("\n");

    // compare two strings
    printf("compare:\n");
    bool is_same = false;
    for(int i = 0; i < strlen(first_name); i++) {
        if(first_name[i] != last_name[i]) {
            printf("not same!\n");
            is_same = false;
            break;
        } else {
            is_same = true;
        }
    }
    if(is_same) {
        printf("same!\n");
    }

    // substring
    char string[12] = "abcdefghijk";
    int pos = substring(string, "ijk");
    printf("substring pos: %d\n", pos);

    // count frequency 
    count_frequency("abcdab");

    // print alphabets
    print_alphabets_using_pointer();

    // find needle in haystack
    char haystack[] = "sadbutsad";
    char needle[] = "but";
    printf("%d\n", find_needle_in_haystack(haystack, needle));

    // repeated string
    char repeated_string[] = "abcac";
    printf("%d\n", repeated_string_count(repeated_string, 14));

    // repeated substring pattern
    char repeated_string2[] = "abcabcabcabc";
    printf("%d\n", repeated_substring_pattern(repeated_string2));
}
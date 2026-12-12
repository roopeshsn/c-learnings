```
gcc 1-first-principles/first.c -o 1-first-principles/first
```

## Pattern to search substring

```
int strStr(char* haystack, char* needle) {
    int h = strlen(haystack);
    int n = strlen(needle);
    if (n == 0) {
        return 0;
    }
    if (n > h) {
        return -1;
    }
    for (int i = 0; i <= h - n; i++) {
        int j = 0;

        while (j < n && haystack[i + j] == needle[j]) {
            j++;
        }

        if (j == n) {
            return i;
        }
    }
    return -1;
}
```
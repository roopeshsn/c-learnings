#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    long long key;
    long long val;
    int used;
} Entry;

typedef struct {
    Entry *data;
    size_t cap;
} HashMap;

static uint64_t hash64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

void hm_init(HashMap *hm, size_t expected_size) {
    hm->cap = 16;
    while (hm->cap < expected_size * 2) {
        hm->cap <<= 1;
    }

    hm->data = calloc(hm->cap, sizeof(Entry));
    if (!hm->data) {
        perror("calloc failed");
        exit(1);
    }
}

void hm_free(HashMap *hm) {
    free(hm->data);
}

int hm_get(HashMap *hm, long long key, long long *out) {
    size_t idx = hash64((uint64_t)key) & (hm->cap - 1);

    while (hm->data[idx].used) {
        if (hm->data[idx].key == key) {
            *out = hm->data[idx].val;
            return 1;
        }
        idx = (idx + 1) & (hm->cap - 1);
    }

    return 0;
}

void hm_add(HashMap *hm, long long key, long long delta) {
    size_t idx = hash64((uint64_t)key) & (hm->cap - 1);

    while (hm->data[idx].used) {
        if (hm->data[idx].key == key) {
            hm->data[idx].val += delta;
            return;
        }
        idx = (idx + 1) & (hm->cap - 1);
    }

    hm->data[idx].used = 1;
    hm->data[idx].key = key;
    hm->data[idx].val = delta;
}

int main() {
    int n = 5;
    HashMap hm;
    hm_init(&hm, n + 1);
    hm_add(&hm, 0, 1);
    hm_add(&hm, 1, 2);
    hm_add(&hm, 2, 3);
    
    long long res = 0;
    hm_get(&hm, 2, &res);
    printf("key: %d, value: %lld\n", 2, res);
    return 0;
}
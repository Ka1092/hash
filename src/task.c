#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t *keys;
    uint32_t *vals;
    uint8_t *used;
    uint32_t capacity;
} H64U32;

static inline uint64_t mix64(uint64_t x) {
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return x;
}

void HT_init(H64U32*ht, uint32_t N) {
    uint64_t capacity = N*10u/7u;
    ht->capacity = capacity;
    ht->vals = malloc(capacity * sizeof(uint32_t));
    ht->keys = malloc(capacity * sizeof(uint32_t));
    ht->used = malloc(capacity * sizeof(uint8_t));
    memset(ht->used, 0, capacity * sizeof(uint8_t));
}

uint32_t HT_insert(H64U32* ht, uint32_t key, uint32_t x, uint32_t *out) {
    uint32_t i = (uint32_t)(mix64(key) % ht->capacity);
    while (ht->used[i]) {
        if (ht->keys[i] == key) {
            *out = ht->vals[i];
            return 1;
        }
        i++;
        if (i >= ht->capacity) {
            i=0;
        }
    }
    ht->keys[i] = key;
    ht->vals[i] = x;
    ht->used[i] = 1;
    return 0;
}

void HT_free(H64U32* ht) {
    free(ht->keys);
    free(ht->used);
    free(ht->vals);
    free(ht);
    return;
}

int main(void) {
    H64U32* ht = malloc(sizeof(H64U32));
    HT_init(ht, 200000);

    uint32_t x=0;
    while (x<200000) {
        uint32_t key, old_val;
        printf("eval %u\n", x);
        fflush(stdout);

        scanf("%u", &key);
        if (HT_insert(ht, key, x, &old_val)) {
            printf("answer %u %u\n", old_val, x);
            fflush(stdout);
            HT_free(ht);
            return 0;
        }
        x++;
    }

    HT_free(ht);
    return 0;
}
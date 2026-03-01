#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t *keys;
    uint64_t *vals;
    uint8_t *used;
    uint32_t capacity;
    uint32_t size;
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
    ht->size = 0;
    ht->vals = malloc(capacity * sizeof(uint64_t));
    ht->keys = malloc(capacity * sizeof(uint64_t));
    ht->used = malloc(capacity * sizeof(uint8_t));
    memset(ht->used, 0, capacity * sizeof(uint8_t));
}

int64_t HT_insert(H64U32* ht, uint64_t key, uint64_t val) {
    uint64_t i = (uint64_t)mix64(key) % ht->capacity;
    while (ht->used[i]) {
        if (ht->keys[i] == key) {
            return ht->vals[i];
        }
        i++;
        if (i >= ht->capacity) {
            i=0;
        }
    }
    ht->keys[i] = key;
    ht->vals[i] = val;
    ht->used[i] = 1;
    ht->size++;
    return -1;
}

void HT_free(H64U32* ht) {
    free(ht->keys);
    free(ht->used);
    free(ht->vals);
    free(ht);
    return;
}
//////////////////////////////////////////////
uint64_t a,b,c, M;

uint64_t func ( uint64_t s ) {
    return ( s * s * a + s * b + c ) % M ;
}

int main(void) {
    scanf("%llu", &M);
    scanf("%llu %llu %llu", &a, &b, &c);


    H64U32 *ht = (H64U32*)malloc(sizeof(H64U32));
    HT_init(ht, 2000000);
    uint64_t i = 1;
    uint64_t j = 0;

    int64_t res;
    while (j <= 2000000 && (res = HT_insert(ht, i, j)) == -1) {
        i = func(i);
        j++;
    }
    printf("%llu %llu", res, j);

    return 0;
}
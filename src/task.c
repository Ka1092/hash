#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t *keys;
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

void HT_init(H64U32 *ht, uint32_t N) {
    uint64_t capacity = N * 10u / 7u;
    ht->capacity = capacity;
    ht->vals = malloc(capacity * sizeof(uint32_t));
    ht->keys = malloc(capacity * sizeof(uint64_t));
    ht->used = malloc(capacity * sizeof(uint8_t));
    memset(ht->used, 0, capacity * sizeof(uint8_t));
}

uint64_t HT_insert(H64U32 *ht, uint64_t key, uint32_t color, uint32_t *out) {
    uint64_t i = (uint64_t) (mix64(key) % ht->capacity);
    while (ht->used[i]) {
        if (ht->keys[i] == key) {
            *out = ht->vals[i];
            return 1;
        }
        i++;
        if (i >= ht->capacity) {
            i = 0;
        }
    }
    ht->keys[i] = key;
    ht->vals[i] = color;
    ht->used[i] = 1;
    return 0;
}

void HT_free(H64U32 *ht) {
    free(ht->keys);
    free(ht->used);
    free(ht->vals);
    free(ht);
    return;
}

int main(void) {
    long N, B;
    scanf("%ld %ld", &N, &B);

    char *str = malloc(N + 1);
    scanf("%s", str);

    H64U32 *ht = malloc(sizeof(H64U32));
    HT_init(ht, N - B + 1);

    uint64_t P = 80306301;
    uint64_t p = 1;

    for (uint32_t i = 1; i < B; i++) {
        p *= P;
    }

    uint64_t hash = 0;
    for (uint32_t i = 0; i < B; i++) {
        hash = hash * P + str[i] - 'a' + 1;
    }
    uint32_t color = 0;
    uint32_t existing;
    if (!HT_insert(ht, hash, color, &existing)) {
        printf("%u ", color);
        color++;
    } else
        printf("%u ", existing);

    for (uint32_t i = B; i < N; i++) {
        hash -= (uint64_t) (str[i-B] - 'a' + 1) * p;
        hash = hash * P + str[i] - 'a' + 1;

        if (!HT_insert(ht, hash, color, &existing)) {
            printf("%u ", color);
            color++;
        } else
            printf("%u ", existing);
    }

    free(str);
    HT_free(ht);
    return 0;
}

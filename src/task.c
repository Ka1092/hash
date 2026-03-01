#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t *keys;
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

void inline HT_init(H64U32*ht, uint32_t N) {
    uint64_t capacity = N*10u/7u;
    ht->capacity = capacity;
    ht->size = 0;
    ht->keys = malloc(capacity * sizeof(uint64_t));
    ht->used = malloc(capacity * sizeof(uint8_t));
    memset(ht->used, 0, capacity * sizeof(uint8_t));
}

int HT_insert(H64U32* ht, uint64_t key) {
    uint64_t i = (uint64_t)mix64(key) % ht->capacity;
    while (ht->used[i]) {
        if (ht->keys[i] == key) {
            return 1;
        }
        i++;
        if (i >= ht->capacity) {
            i=0;
        }
    }
    ht->keys[i] = key;
    ht->used[i] = 1;
    ht->size++;
    return 0;
}

void HT_free(H64U32* ht) {
    free(ht->keys);
    free(ht->used);
    free(ht);
    return;
}

int main(void) {
    FILE *fin = fopen("input.bin", "rb");
    int32_t N;
    fread(&N, sizeof(int32_t), 1, fin);

    uint32_t* _keys = malloc(N * sizeof(uint32_t));
    uint64_t k = 0;
    H64U32 *ht = malloc(sizeof(H64U32));
    HT_init(ht, N);
    for (uint32_t i = 0; i < N; i++) {
        int32_t x;
        fread(&x, sizeof(int32_t), 1, fin);
        uint64_t key = (uint64_t)(uint32_t)x;
        if (!HT_insert(ht,key)) {
            _keys[k++] = key;
        }
    }

    fclose(fin);

    FILE *fout = fopen("output.bin", "wb");
    fwrite(&k, sizeof(uint32_t), 1, fout);
    for (uint32_t i = 0; i < k; i++) {
        fwrite(&_keys[i], sizeof(uint32_t), 1, fout);
    }
    fclose(fout);
    HT_free(ht);

    return 0;
}
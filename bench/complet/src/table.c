#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
// Table de hachage simple :开放式 adressage, 10000 entrées
#define CAP 20011
typedef struct { uint64_t k; uint64_t v; int used; } Entry;
static Entry *tab;
static uint64_t hash_u64(uint64_t x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    return x;
}
int main(void) {
    tab = calloc(CAP, sizeof(Entry));
    uint64_t n = 10000ULL;
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (uint64_t i = 0; i < n; ++i) {
        uint64_t h = hash_u64(i) % CAP;
        while (tab[h].used) h = (h + 1) % CAP;
        tab[h].k = i; tab[h].v = i * i; tab[h].used = 1;
    }
    uint64_t sum = 0;
    for (uint64_t i = 0; i < n; ++i) {
        uint64_t h = hash_u64(i) % CAP;
        while (tab[h].used) {
            if (tab[h].k == i) { sum += tab[h].v; break; }
            h = (h + 1) % CAP;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    free(tab);
    return 0;
}
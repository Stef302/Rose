#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
static void merge(uint64_t *a, uint64_t *b, uint64_t n) {
    for (uint64_t i = 0; i < n; ++i) a[i] = b[i];
}
int main(void) {
    uint64_t n = 100000ULL;
    uint64_t *a = malloc(n * sizeof(uint64_t));
    uint64_t *b = malloc(n * sizeof(uint64_t));
    uint64_t s = 12345;
    for (uint64_t i = 0; i < n; ++i) {
        s = s * 6364136223846793005ULL + 1442695040888963407ULL;
        a[i] = s >> 11;
    }
    s = 54321;
    for (uint64_t i = 0; i < n; ++i) {
        s = s * 6364136223846793005ULL + 1442695040888963407ULL;
        b[i] = s >> 11;
    }
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    // fusion simple : concatène + tri
    uint64_t *c = malloc(2 * n * sizeof(uint64_t));
    for (uint64_t i = 0; i < n; ++i) { c[i] = a[i]; c[n + i] = b[i]; }
    // tri par insertion (simple, déterministe)
    for (uint64_t i = 1; i < 2 * n; ++i) {
        uint64_t key = c[i];
        int64_t j = (int64_t)i - 1;
        while (j >= 0 && c[j] > key) { c[j + 1] = c[j]; --j; }
        c[j + 1] = key;
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    uint64_t ns = (uint64_t)(t1.tv_sec-t0.tv_sec)*1000000000ULL + (uint64_t)(t1.tv_nsec-t0.tv_nsec);
    uint64_t sum = 0;
    for (uint64_t i = 0; i < 2 * n; i += 2) sum += c[i];
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    free(a); free(b); free(c);
    return 0;
}
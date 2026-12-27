#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
static int cmp_u64(const void *a, const void *b) {
    uint64_t x = *(const uint64_t*)a, y = *(const uint64_t*)b;
    return (x > y) - (x < y);
}
int main(void) {
    uint64_t n = 1000000ULL;
    uint64_t *arr = malloc(n * sizeof(uint64_t));
    // remplissage pseudo-aléatoire déterministe (LCG)
    uint64_t s = 12345;
    for (uint64_t i = 0; i < n; ++i) {
        s = s * 6364136223846793005ULL + 1442695040888963407ULL;
        arr[i] = s >> 11;
    }
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    qsort(arr, n, sizeof(uint64_t), cmp_u64);
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    // somme des indices pairs (vérification déterministe)
    uint64_t sum = 0;
    for (uint64_t i = 0; i < n; i += 2) sum += arr[i];
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    free(arr);
    return 0;
}
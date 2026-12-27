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
    uint64_t s = 12345;
    for (uint64_t i = 0; i < n; ++i) {
        s = s * 6364136223846793005ULL + 1442695040888963407ULL;
        arr[i] = s >> 11;
    }
    qsort(arr, n, sizeof(uint64_t), cmp_u64);
    // recherche binaire de 10^6 valeurs
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    uint64_t found = 0;
    uint64_t lo, hi, mid;
    for (uint64_t q = 0; q < 1000000ULL; ++q) {
        uint64_t target = (q * 2654435761ULL) >> 12;
        lo = 0; hi = n;
        while (lo < hi) {
            mid = (lo + hi) / 2;
            if (arr[mid] < target) lo = mid + 1;
            else hi = mid;
        }
        if (lo < n && arr[lo] == target) found++;
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", found, ns);
    free(arr);
    return 0;
}
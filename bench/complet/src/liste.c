#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
int main(void) {
    uint64_t n = 200000ULL;
    uint64_t *arr = malloc(n * sizeof(uint64_t));
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (uint64_t i = 0; i < n; ++i) arr[i] = i + 1;
    uint64_t sum = 0;
    for (uint64_t i = 0; i < n; ++i) sum += arr[i];
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    free(arr);
    return 0;
}
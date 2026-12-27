#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdbool.h>
#include <stdlib.h>
int main(void) {
    uint64_t n = 10000000ULL;
    bool * sieve = calloc(n + 1, sizeof(bool));
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (uint64_t i = 2; i * i <= n; ++i) {
        if (!sieve[i]) {
            for (uint64_t j = i * i; j <= n; j += i) sieve[j] = true;
        }
    }
    uint64_t count = 0;
    for (uint64_t i = 2; i <= n; ++i) if (!sieve[i]) ++count;
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", count, ns);
    free(sieve);
    return 0;
}
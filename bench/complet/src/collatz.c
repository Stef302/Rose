#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
int main(void) {
    uint64_t n = 1000000ULL;
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    uint64_t max_len = 0;
    uint64_t max_start = 0;
    for (uint64_t i = 1; i <= n; ++i) {
        uint64_t x = i;
        uint64_t len = 0;
        while (x != 1) {
            x = (x % 2 == 0) ? x / 2 : 3 * x + 1;
            len++;
        }
        if (len > max_len) { max_len = len; max_start = i; }
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", max_start, ns);
    return 0;
}
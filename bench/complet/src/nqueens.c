#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
// N-reines N=12 par backtracking
static int N = 12;
static int count_solutions(int row, uint64_t cols, uint64_t d1, uint64_t d2) {
    if (row == N) return 1;
    int total = 0;
    uint64_t avail = ~(cols | d1 | d2) & ((1ULL << N) - 1);
    while (avail) {
        uint64_t p = avail & (-avail);
        avail ^= p;
        total += count_solutions(row + 1, cols | p, ((d1 | p) << 1) & ((1ULL << N) - 1), ((d2 | p) >> 1));
    }
    return total;
}
int main(void) {
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    int r = count_solutions(0, 0, 0, 0);
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%d\nINTERNAL_NS:%" PRIu64 "\n", r, ns);
    return 0;
}
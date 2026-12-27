#include <stdio.h>
#include <time.h>
int main() {
    unsigned long long total = 0;
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (unsigned long long a = 1; a <= 10000000ULL; ++a) {
        total += a * a;
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    long long ns = (t1.tv_sec - t0.tv_sec) * 1000000000LL + (t1.tv_nsec - t0.tv_nsec);
    printf("RESULT:%llu\n", total);
    printf("INTERNAL_NS:%lld\n", ns);
    return 0;
}
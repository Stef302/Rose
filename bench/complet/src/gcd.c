#include <stdio.h>
#include "bigint.h"
int main(void) {
    struct timespec t0, t1;
    Big a, b;
    big_init(&a); big_init(&b);
    // ga = "1234567890" * 200, gb = "9876543210" * 200
    char sa[2048], sb[2048];
    for (int i = 0; i < 200; i++) { memcpy(sa + i*10, "1234567890", 10); }
    for (int i = 0; i < 200; i++) { memcpy(sb + i*10, "9876543210", 10); }
    sa[2000] = '\0'; sb[2000] = '\0';
    big_from_str(&a, sa);
    big_from_str(&b, sb);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    Big g; big_init(&g);
    big_gcd(&g, &a, &b);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    char *s = big_str(&g);
    uint64_t ns = (uint64_t)(t1.tv_sec-t0.tv_sec)*1000000000ULL + (uint64_t)(t1.tv_nsec-t0.tv_nsec);
    printf("RESULT:%s\nINTERNAL_NS:%" PRIu64 "\n", s, ns);
    free(s); big_free(&a); big_free(&b); big_free(&g);
    return 0;
}
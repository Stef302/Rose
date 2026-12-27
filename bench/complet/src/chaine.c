#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    uint64_t n = 50000ULL;
    char *s = malloc(1);
    s[0] = '\0';
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (uint64_t i = 0; i < n; ++i) {
        char tmp[64];
        snprintf(tmp, sizeof(tmp), "%llu", i);
        uint64_t len = strlen(s);
        s = realloc(s, len + strlen(tmp) + 1);
        strcpy(s + len, tmp);
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%zu\nINTERNAL_NS:%" PRIu64 "\n", strlen(s), ns);
    free(s);
    return 0;
}
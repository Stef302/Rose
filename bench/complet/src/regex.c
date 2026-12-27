#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
// Regex : 10^4 match sur un texte déterministe
int main(void) {
    uint64_t n = 10000ULL;
    // texte déterministe : lignes "key=value"
    char **lines = malloc(n * sizeof(char*));
    for (uint64_t i = 0; i < n; ++i) {
        lines[i] = malloc(64);
        snprintf(lines[i], 64, "key_%llu=%llu", (i * 7919) % n, i * i);
    }
    regex_t re;
    regcomp(&re, "^key_[0-9]+=[0-9]+$", REG_EXTENDED);
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    uint64_t matches = 0;
    for (uint64_t i = 0; i < n; ++i) {
        if (regexec(&re, lines[i], 0, NULL, 0) == 0) matches++;
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", matches, ns);
    regfree(&re);
    for (uint64_t i = 0; i < n; ++i) free(lines[i]);
    free(lines);
    return 0;
}
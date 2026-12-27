#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
// JSON : parse/encode simple (objets {"k":v})
int main(void) {
    uint64_t n = 10000ULL;
    // construction d'un tableau d'objets JSON
    char **objs = malloc(n * sizeof(char*));
    for (uint64_t i = 0; i < n; ++i) {
        objs[i] = malloc(64);
        snprintf(objs[i], 64, "{\"id\":%llu,\"name\":\"item_%llu\",\"value\":%llu}", i, i, i * i);
    }
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    // "parse" : compte des paires clé-valeur (simple, déterministe)
    uint64_t pairs = 0;
    for (uint64_t i = 0; i < n; ++i) {
        const char *p = objs[i];
        while ((p = strchr(p, '"')) != NULL) {
            pairs++;
            p++;
        }
    }
    // "encode" : concatène tout
    uint64_t total_len = 0;
    for (uint64_t i = 0; i < n; ++i) total_len += strlen(objs[i]);
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", pairs, ns);
    for (uint64_t i = 0; i < n; ++i) free(objs[i]);
    free(objs);
    return 0;
}
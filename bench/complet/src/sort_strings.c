#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
static int cmp_str(const void *a, const void *b) {
    return strcmp(*(const char**)a, *(const char**)b);
}
int main(void) {
    uint64_t n = 100000ULL;
    char **arr = malloc(n * sizeof(char*));
    for (uint64_t i = 0; i < n; ++i) {
        arr[i] = malloc(32);
        snprintf(arr[i], 32, "key_%08llu", (i * 7919) % n);
    }
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    qsort(arr, n, sizeof(char*), cmp_str);
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    // somme des longueurs (vérification déterministe)
    uint64_t sum = 0;
    for (uint64_t i = 0; i < n; ++i) sum += strlen(arr[i]);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    for (uint64_t i = 0; i < n; ++i) free(arr[i]);
    free(arr);
    return 0;
}
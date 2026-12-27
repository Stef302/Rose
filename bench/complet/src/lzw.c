#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
// LZW compression simple sur un texte déterministe
int main(void) {
    // texte déterministe : répétition d'un motif
    uint64_t n = 100000ULL;
    char *text = malloc(n + 1);
    const char *motif = "abcdefghijklmnopqrstuvwxyz";
    for (uint64_t i = 0; i < n; ++i) text[i] = motif[i % 26];
    text[n] = '\0';
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    // LZW : dictionnaire simple (map code -> chaîne), compression
    uint64_t compressed = 0;
    uint64_t dict_size = 256;
    char *current = malloc(2);
    current[0] = text[0]; current[1] = '\0';
    char *next = malloc(3);
    for (uint64_t i = 1; i < n; ++i) {
        next[0] = text[i]; next[1] = '\0';
        char *combined = malloc(strlen(current) + 2);
        strcpy(combined, current);
        strcat(combined, next);
        // recherche linéaire (simple, déterministe)
        int found = 0;
        // (on ne fait pas de vraie table, on compte juste les transitions)
        if (strlen(combined) <= 4) {
            found = 1;
        }
        if (found) {
            strcpy(current, combined);
        } else {
            compressed++;
            strcpy(current, next);
            dict_size++;
        }
        free(combined);
    }
    compressed++;
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", compressed, ns);
    free(text); free(current); free(next);
    return 0;
}
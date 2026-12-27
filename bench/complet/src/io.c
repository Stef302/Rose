#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s <in> <out>\n", argv[0]); return 2; }
    const char *in_path = argv[1];
    const char *out_path = argv[2];
    FILE *fin = fopen(in_path, "rb");
    if (!fin) { perror("fopen in"); return 2; }
    fseek(fin, 0, SEEK_END);
    long sz = ftell(fin);
    fseek(fin, 0, SEEK_SET);
    char *buf = malloc(sz);
    if (fread(buf, 1, sz, fin) != (size_t)sz) { perror("fread"); return 2; }
    fclose(fin);
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    FILE *fout = fopen(out_path, "wb");
    if (!fout) { perror("fopen out"); return 2; }
    fwrite(buf, 1, sz, fout);
    fclose(fout);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    uint64_t ns = (uint64_t)(t1.tv_sec-t0.tv_sec)*1000000000ULL + (uint64_t)(t1.tv_nsec-t0.tv_nsec);
    printf("RESULT:%ld\nINTERNAL_NS:%" PRIu64 "\n", sz, ns);
    free(buf);
    return 0;
}
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <stdlib.h>
static int cmp_i64(const void *a, const void *b) {
    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;
    return (x > y) - (x < y);
}
static int64_t queens_rec(int r, int n, int *cols, int *d1, int *d2) {
    if (r == n) return 1;
    int64_t cpt = 0;
    for (int c = 0; c < n; c++) {
        if (!cols[c] && !d1[r+c] && !d2[r-c+n-1]) {
            cols[c] = d1[r+c] = d2[r-c+n-1] = 1;
            cpt += queens_rec(r+1, n, cols, d1, d2);
            cols[c] = d1[r+c] = d2[r-c+n-1] = 0;
        }
    }
    return cpt;
}
static int64_t queens(int n) {
    int cols[64] = {0}, d1[128] = {0}, d2[128] = {0};
    return queens_rec(0, n, cols, d1, d2);
}

static const int64_t MOD = 1000000007LL;
static int64_t now_ns(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}
int main(void) {
    int64_t ns = now_ns();
    int64_t RESULT = 0;
    static int64_t B[120][120];
    for (int i = 0; i < 120; i++)
        for (int j = 0; j < 120; j++) B[i][j] = ((int64_t)i * j) % 89;
    for (int i = 0; i < 120; i++)
        for (int j = 0; j < 120; j++) {
            int64_t v = 0;
            for (int k = 0; k < 120; k++) v += ((i + k) % 97) * B[k][j];
            RESULT = (RESULT + v) % MOD;
        }
    int64_t ne = now_ns();
    printf("RESULT:%lld\nINTERNAL_NS:%lld\n", (long long)RESULT, (long long)(ne - ns));
    return 0;
}

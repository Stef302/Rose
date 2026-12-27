#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#define N 200
int main(void) {
    double *A = malloc(N*N*sizeof(double));
    double *B = malloc(N*N*sizeof(double));
    double *C = calloc(N*N, sizeof(double));
    for (int i = 0; i < N*N; ++i) { A[i] = (double)(i % 100); B[i] = (double)((i*7) % 100); }
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            double s = 0;
            for (int k = 0; k < N; ++k) s += A[i*N+k] * B[k*N+j];
            C[i*N+j] = s;
        }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    double sum = 0;
    for (int i = 0; i < N*N; ++i) sum += C[i];
    printf("RESULT:%.0f\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    free(A); free(B); free(C);
    return 0;
}
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
// Pile (stack) : 10^6 push/pop
typedef struct StackNode {
    uint64_t val;
    struct StackNode *next;
} StackNode;
int main(void) {
    uint64_t n = 1000000ULL;
    StackNode *top = NULL;
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (uint64_t i = 0; i < n; ++i) {
        StackNode *node = malloc(sizeof(StackNode));
        node->val = i;
        node->next = top;
        top = node;
    }
    uint64_t sum = 0;
    while (top) {
        sum += top->val;
        StackNode *next = top->next;
        free(top);
        top = next;
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    return 0;
}
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
// File (queue) : 10^6 enqueue/dequeue (liste chaînée)
typedef struct QueueNode {
    uint64_t val;
    struct QueueNode *next;
} QueueNode;
int main(void) {
    uint64_t n = 1000000ULL;
    QueueNode *head = NULL, *tail = NULL;
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (uint64_t i = 0; i < n; ++i) {
        QueueNode *node = malloc(sizeof(QueueNode));
        node->val = i;
        node->next = NULL;
        if (tail) tail->next = node;
        else head = node;
        tail = node;
    }
    uint64_t sum = 0;
    while (head) {
        sum += head->val;
        QueueNode *next = head->next;
        free(head);
        head = next;
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%" PRIu64 "\nINTERNAL_NS:%" PRIu64 "\n", sum, ns);
    return 0;
}
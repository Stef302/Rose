#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
// Trie (arbre binaire de recherche) : insertion + parcours
typedef struct TrieNode {
    struct TrieNode *children[26];
    int is_end;
} TrieNode;
static TrieNode *new_node(void) {
    TrieNode *n = calloc(1, sizeof(TrieNode));
    return n;
}
static void trie_insert(TrieNode *root, const char *word) {
    TrieNode *cur = root;
    for (const char *p = word; *p; ++p) {
        int c = *p - 'a';
        if (c < 0 || c >= 26) continue;
        if (!cur->children[c]) cur->children[c] = new_node();
        cur = cur->children[c];
    }
    cur->is_end = 1;
}
static int trie_count(TrieNode *root) {
    if (!root) return 0;
    int c = root->is_end ? 1 : 0;
    for (int i = 0; i < 26; ++i) c += trie_count(root->children[i]);
    return c;
}
int main(void) {
    uint64_t n = 100000ULL;
    TrieNode *root = new_node();
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (uint64_t i = 0; i < n; ++i) {
        char word[32];
        snprintf(word, sizeof(word), "mot_%08llu", (i * 7919) % n);
        trie_insert(root, word);
    }
    int count = trie_count(root);
    clock_gettime(CLOCK_MONOTONIC, &b);
    uint64_t ns = (uint64_t)(b.tv_sec-a.tv_sec)*1000000000ULL + (uint64_t)(b.tv_nsec-a.tv_nsec);
    printf("RESULT:%d\nINTERNAL_NS:%" PRIu64 "\n", count, ns);
    return 0;
}
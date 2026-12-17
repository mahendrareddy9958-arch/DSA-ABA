/*
 * P12 : Word-Frequency Analyser using SEPARATE CHAINING   (Topic: Hashing)
 * Reads any text from stdin until EOF, ignores case and punctuation, counts
 * every distinct word in a hash table with chaining, and reports statistics
 * and the 5 most frequent words (ties broken alphabetically).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 13
#define WORD_LEN   50
#define MAX_WORDS  5000

typedef struct Entry {
    char word[WORD_LEN];
    int  count;
    struct Entry *next;
} Entry;

static Entry *table[TABLE_SIZE];

static unsigned hashWord(const char *w) {         /* polynomial rolling hash */
    unsigned h = 0;
    while (*w) h = h * 31u + (unsigned char)*w++;
    return h % TABLE_SIZE;
}

static void addWord(const char *w) {
    unsigned h = hashWord(w);
    for (Entry *e = table[h]; e; e = e->next)
        if (strcmp(e->word, w) == 0) { e->count++; return; }
    Entry *e = (Entry *)malloc(sizeof(Entry));
    strcpy(e->word, w);
    e->count = 1;
    e->next = table[h];                            /* insert at head of chain */
    table[h] = e;
}

static int cmp(const void *a, const void *b) {
    const Entry *x = *(Entry *const *)a, *y = *(Entry *const *)b;
    if (x->count != y->count) return y->count - x->count;
    return strcmp(x->word, y->word);
}

int main(void) {
    char w[WORD_LEN];
    int  len = 0, c, total = 0;

    while ((c = getchar()) != EOF) {
        if (isalpha(c)) {
            if (len < WORD_LEN - 1) w[len++] = (char)tolower(c);
        } else if (len > 0) {
            w[len] = '\0'; addWord(w); total++; len = 0;
        }
    }
    if (len > 0) { w[len] = '\0'; addWord(w); total++; }

    if (total == 0) { printf("No words found\n"); return 0; }

    static Entry *all[MAX_WORDS];
    int distinct = 0, longest = 0;
    printf("Bucket chain lengths:");
    for (int i = 0; i < TABLE_SIZE; i++) {
        int chain = 0;
        for (Entry *e = table[i]; e; e = e->next) {
            if (distinct < MAX_WORDS) all[distinct++] = e;
            chain++;
        }
        if (chain > longest) longest = chain;
        printf(" %d", chain);
    }
    printf("\nTotal words    : %d\n", total);
    printf("Distinct words : %d\n", distinct);
    printf("Load factor    : %.2f (distinct/%d buckets)\n", (double)distinct / TABLE_SIZE, TABLE_SIZE);
    printf("Longest chain  : %d\n", longest);

    qsort(all, distinct, sizeof(Entry *), cmp);
    int top = distinct < 5 ? distinct : 5;
    printf("Top %d words:\n", top);
    for (int i = 0; i < top; i++)
        printf("  %d. %-12s %d\n", i + 1, all[i]->word, all[i]->count);

    for (int i = 0; i < TABLE_SIZE; i++)
        for (Entry *e = table[i]; e;) { Entry *t = e->next; free(e); e = t; }
    return 0;
}

/*
 * P11 : Parking-Permit Table - Open Addressing with LINEAR PROBING
 *                                                       (Topic: Hashing)
 * Input : size m
 *         then m commands:  I k  insert permit k      S k  search permit k
 *                           D k  delete permit k      P    print the table
 * Hash function h(k) = k mod size.  Deletion uses TOMBSTONES (DELETED state)
 * so that probe chains are not broken.
 */
#include <stdio.h>

#define MAXT 101
enum { EMPTY = 0, OCCUPIED = 1, DELETED = 2 };

static int table[MAXT], state[MAXT], size;

static int hash(int k) { return ((k % size) + size) % size; }

static int insertKey(int k, int *probes) {
    int h = hash(k), slot = -1, i;
    for (i = 0; i < size; i++) {
        int pos = (h + i) % size;
        if (state[pos] == EMPTY) { if (slot < 0) slot = pos; break; }
        if (state[pos] == DELETED) { if (slot < 0) slot = pos; }
        else if (table[pos] == k) return -2;                 /* duplicate */
    }
    if (slot < 0) return -1;                                  /* table full */
    table[slot] = k; state[slot] = OCCUPIED;
    *probes = (slot - h + size) % size + 1;
    return slot;
}

static int searchKey(int k, int *probes) {
    int h = hash(k);
    for (int i = 0; i < size; i++) {
        int pos = (h + i) % size;
        if (state[pos] == EMPTY) { *probes = i + 1; return -1; }
        if (state[pos] == OCCUPIED && table[pos] == k) { *probes = i + 1; return pos; }
    }
    *probes = size;
    return -1;
}

int main(void) {
    int m;
    if (scanf("%d", &size) != 1 || size < 1 || size >= MAXT) {
        printf("ERROR: table size must be 1..%d\n", MAXT - 1);
        return 1;
    }
    if (scanf("%d", &m) != 1) { printf("ERROR: missing command count\n"); return 1; }
    while (m--) {
        char c; int k, probes = 0, r;
        if (scanf(" %c", &c) != 1) break;
        switch (c) {
        case 'I':
            scanf("%d", &k);
            r = insertKey(k, &probes);
            if (r == -2)      printf("Permit %d already exists\n", k);
            else if (r == -1) printf("Permit %d rejected: table is full\n", k);
            else printf("Permit %d stored in slot %d (probes: %d)\n", k, r, probes);
            break;
        case 'S':
            scanf("%d", &k);
            r = searchKey(k, &probes);
            if (r >= 0) printf("Permit %d found at slot %d (probes: %d)\n", k, r, probes);
            else        printf("Permit %d not found (probes: %d)\n", k, probes);
            break;
        case 'D':
            scanf("%d", &k);
            r = searchKey(k, &probes);
            if (r >= 0) { state[r] = DELETED; printf("Permit %d deleted from slot %d\n", k, r); }
            else printf("Permit %d not found, nothing deleted\n", k);
            break;
        case 'P': {
            int used = 0;
            for (int i = 0; i < size; i++) {
                printf("  [%2d] ", i);
                if (state[i] == OCCUPIED) { printf("%d\n", table[i]); used++; }
                else if (state[i] == DELETED) printf("<deleted>\n");
                else printf("-\n");
            }
            printf("  Load factor = %d/%d = %.2f\n", used, size, (double)used / size);
            break;
        }
        default: printf("Unknown command '%c'\n", c);
        }
    }
    return 0;
}

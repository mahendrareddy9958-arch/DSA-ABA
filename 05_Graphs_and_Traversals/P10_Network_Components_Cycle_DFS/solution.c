/*
 * P10 : Campus Network - Components and Cycle Detection using DFS
 *                                                  (Topic: Graph traversal)
 * Graph stored as an ADJACENCY LIST (undirected, parallel cables allowed).
 * Input : n m   (computers 0..n-1, m cables)  followed by m lines "u v".
 * Output: connected components (DFS order), whether a cable loop exists, and
 *         the number of redundant cables = m - n + (#components).
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXN 100

typedef struct Edge {
    int to, id;
    struct Edge *next;
} Edge;

static Edge *head[MAXN], *tail[MAXN];
static int   visited[MAXN], hasCycle, n;

static void addArc(int u, int v, int id) {
    Edge *e = (Edge *)malloc(sizeof(Edge));
    e->to = v; e->id = id; e->next = NULL;
    if (tail[u]) tail[u]->next = e; else head[u] = e;      /* append at tail */
    tail[u] = e;
}

static void dfs(int u, int parentEdge, int *first) {
    visited[u] = 1;
    printf(*first ? "%d" : " %d", u);
    *first = 0;
    for (Edge *e = head[u]; e; e = e->next) {
        if (e->id == parentEdge) continue;     /* do not walk back along same cable */
        if (visited[e->to]) hasCycle = 1;      /* reached an old vertex => loop */
        else dfs(e->to, e->id, first);
    }
}

int main(void) {
    int m;
    if (scanf("%d %d", &n, &m) != 2 || n < 1 || n > MAXN || m < 0) {
        printf("ERROR: need 1<=n<=%d, m>=0\n", MAXN);
        return 1;
    }
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2 || u < 0 || v < 0 || u >= n || v >= n) {
            printf("ERROR: invalid cable %d\n", i + 1);
            return 1;
        }
        addArc(u, v, i);
        if (u != v) addArc(v, u, i);            /* self-loop stored once */
    }

    int comps = 0;
    for (int s = 0; s < n; s++) {
        if (visited[s]) continue;
        comps++;
        int first = 1;
        printf("Component %d (DFS order): ", comps);
        dfs(s, -1, &first);
        printf("\n");
    }
    printf("Number of connected components: %d\n", comps);
    printf("Cable loop present: %s\n", hasCycle ? "YES" : "NO");
    printf("Redundant cables (m - n + components): %d\n", m - n + comps);

    for (int i = 0; i < n; i++)
        for (Edge *e = head[i]; e;) { Edge *t = e->next; free(e); e = t; }
    return 0;
}

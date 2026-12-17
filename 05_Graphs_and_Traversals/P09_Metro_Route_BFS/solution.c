/*
 * P09 : Metro Route Finder - fewest stops using BFS   (Topic: Graph traversal)
 * Graph stored as an ADJACENCY MATRIX (stations <= 50, undirected).
 * Input : n m
 *         n station names
 *         m lines "A B"  (a direct track between stations A and B)
 *         source destination
 */
#include <stdio.h>
#include <string.h>

#define MAXN 50
#define NLEN 20

static int  n, adj[MAXN][MAXN];
static char name[MAXN][NLEN];

static int find(const char *s) {
    for (int i = 0; i < n; i++) if (strcmp(name[i], s) == 0) return i;
    return -1;
}

int main(void) {
    int m;
    if (scanf("%d %d", &n, &m) != 2 || n < 1 || n > MAXN || m < 0) {
        printf("ERROR: need 1<=n<=%d, m>=0\n", MAXN);
        return 1;
    }
    for (int i = 0; i < n; i++) scanf("%19s", name[i]);
    for (int i = 0; i < m; i++) {
        char a[NLEN], b[NLEN];
        scanf("%19s %19s", a, b);
        int u = find(a), v = find(b);
        if (u < 0 || v < 0) { printf("ERROR: unknown station in track %d\n", i + 1); return 1; }
        adj[u][v] = adj[v][u] = 1;
    }
    char sName[NLEN], dName[NLEN];
    scanf("%19s %19s", sName, dName);
    int src = find(sName), dst = find(dName);
    if (src < 0 || dst < 0) { printf("ERROR: unknown source/destination\n"); return 1; }

    int dist[MAXN], parent[MAXN], order[MAXN], queue[MAXN];
    int front = 0, rear = 0, cnt = 0;
    for (int i = 0; i < n; i++) { dist[i] = -1; parent[i] = -1; }

    dist[src] = 0;
    queue[rear++] = src;
    while (front < rear) {                          /* BFS */
        int u = queue[front++];
        order[cnt++] = u;
        for (int v = 0; v < n; v++)
            if (adj[u][v] && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                queue[rear++] = v;
            }
    }

    printf("BFS order from %s:", name[src]);
    for (int i = 0; i < cnt; i++) printf(" %s", name[order[i]]);
    printf("\n");

    int maxd = dist[order[cnt - 1]];
    for (int d = 0; d <= maxd; d++) {
        printf("  %d stop(s) away:", d);
        for (int i = 0; i < cnt; i++) if (dist[order[i]] == d) printf(" %s", name[order[i]]);
        printf("\n");
    }

    if (dist[dst] == -1) {
        printf("No route from %s to %s\n", name[src], name[dst]);
        return 0;
    }
    int path[MAXN], len = 0;
    for (int v = dst; v != -1; v = parent[v]) path[len++] = v;
    printf("Shortest route (%d hop(s)): ", dist[dst]);
    for (int i = len - 1; i >= 0; i--) printf(i < len - 1 ? " -> %s" : "%s", name[path[i]]);
    printf("\n");
    return 0;
}

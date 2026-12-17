/*
 * P08 : Product-Price BST : LCA, Floor, Ceiling and Range Sum
 *                                              (Topic: Binary Search Trees)
 * Input : n, then n prices (BST built by insertion), then q, then q queries
 *    L a b  lowest common ancestor of prices a and b
 *    F x    floor   : largest price  <= x
 *    C x    ceiling : smallest price >= x
 *    R a b  count and sum of prices in the range [a, b]
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

static Node *newNode(int k) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = k; n->left = n->right = NULL;
    return n;
}
static Node *insert(Node *r, int k) {
    if (!r) return newNode(k);
    if (k < r->key)      r->left  = insert(r->left,  k);
    else if (k > r->key) r->right = insert(r->right, k);
    return r;                                   /* duplicates ignored */
}
static int contains(Node *r, int k) {
    while (r) {
        if (k == r->key) return 1;
        r = (k < r->key) ? r->left : r->right;
    }
    return 0;
}

/* LCA: the first node on the path where a and b split apart */
static Node *lca(Node *r, int a, int b) {
    while (r) {
        if (a < r->key && b < r->key)      r = r->left;
        else if (a > r->key && b > r->key) r = r->right;
        else return r;
    }
    return NULL;
}

static Node *floorNode(Node *r, int x) {
    Node *best = NULL;
    while (r) {
        if (r->key == x) return r;
        if (r->key < x) { best = r; r = r->right; }
        else r = r->left;
    }
    return best;
}
static Node *ceilNode(Node *r, int x) {
    Node *best = NULL;
    while (r) {
        if (r->key == x) return r;
        if (r->key > x) { best = r; r = r->left; }
        else r = r->right;
    }
    return best;
}

static void rangeStats(Node *r, int a, int b, int *cnt, long *sum) {
    if (!r) return;
    if (r->key > a) rangeStats(r->left, a, b, cnt, sum);     /* prune */
    if (r->key >= a && r->key <= b) { (*cnt)++; *sum += r->key; }
    if (r->key < b) rangeStats(r->right, a, b, cnt, sum);    /* prune */
}
static void destroy(Node *r) { if (r) { destroy(r->left); destroy(r->right); free(r); } }

int main(void) {
    int n, q;
    Node *root = NULL;
    if (scanf("%d", &n) != 1 || n < 1) { printf("ERROR: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++) {
        int k;
        if (scanf("%d", &k) != 1) { printf("ERROR: bad input\n"); return 1; }
        root = insert(root, k);
    }
    if (scanf("%d", &q) != 1) q = 0;
    while (q--) {
        char c; int a, b;
        if (scanf(" %c", &c) != 1) break;
        if (c == 'L') {
            scanf("%d %d", &a, &b);
            if (!contains(root, a) || !contains(root, b))
                printf("LCA(%d,%d): undefined, a price is not in the tree\n", a, b);
            else
                printf("LCA(%d,%d) = %d\n", a, b, lca(root, a, b)->key);
        } else if (c == 'F') {
            scanf("%d", &a);
            Node *p = floorNode(root, a);
            if (p) printf("Floor(%d) = %d\n", a, p->key);
            else   printf("Floor(%d) = NONE\n", a);
        } else if (c == 'C') {
            scanf("%d", &a);
            Node *p = ceilNode(root, a);
            if (p) printf("Ceiling(%d) = %d\n", a, p->key);
            else   printf("Ceiling(%d) = NONE\n", a);
        } else if (c == 'R') {
            scanf("%d %d", &a, &b);
            int cnt = 0; long sum = 0;
            rangeStats(root, a, b, &cnt, &sum);
            printf("Range [%d,%d]: count = %d, sum = %ld\n", a, b, cnt, sum);
        } else printf("Unknown query '%c'\n", c);
    }
    destroy(root);
    return 0;
}

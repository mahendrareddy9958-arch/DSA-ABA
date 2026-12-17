/*
 * P04 : Family-Tree Symmetry, Diameter & Level Sums   (Topic: Trees)
 * Input is a binary tree in level order (-1 = null). The program reports
 *   1. whether the tree is a mirror image of itself (symmetric),
 *   2. the diameter (longest path between any two nodes),
 *   3. the sum of node values at every level.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXN 200

typedef struct Node {
    int val;
    struct Node *left, *right;
} Node;

static Node *newNode(int v) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->val = v; n->left = n->right = NULL;
    return n;
}

static Node *build(const int a[], int n) {
    if (n == 0 || a[0] == -1) return NULL;
    Node *root = newNode(a[0]);
    Node *queue[MAXN];
    int front = 0, rear = 0, i = 1;
    queue[rear++] = root;
    while (front < rear && i < n) {
        Node *cur = queue[front++];
        if (i < n) { if (a[i] != -1) { cur->left  = newNode(a[i]); queue[rear++] = cur->left;  } i++; }
        if (i < n) { if (a[i] != -1) { cur->right = newNode(a[i]); queue[rear++] = cur->right; } i++; }
    }
    return root;
}

/* two subtrees are mirrors if values match and children cross-match */
static int isMirror(Node *a, Node *b) {
    if (!a && !b) return 1;
    if (!a || !b) return 0;
    return a->val == b->val && isMirror(a->left, b->right) && isMirror(a->right, b->left);
}

static int best = 0;                         /* diameter in edges */
static int height(Node *t) {                 /* height in nodes; NULL = 0 */
    if (!t) return 0;
    int l = height(t->left), r = height(t->right);
    if (l + r > best) best = l + r;          /* path through t uses l+r edges */
    return 1 + (l > r ? l : r);
}

static void levelSums(Node *root) {
    Node *queue[MAXN];
    int front = 0, rear = 0, level = 0;
    queue[rear++] = root;
    while (front < rear) {
        int cnt = rear - front, sum = 0;
        while (cnt--) {
            Node *c = queue[front++];
            sum += c->val;
            if (c->left)  queue[rear++] = c->left;
            if (c->right) queue[rear++] = c->right;
        }
        printf("  Level %d sum = %d\n", level++, sum);
    }
}
static void destroy(Node *t) { if (t) { destroy(t->left); destroy(t->right); free(t); } }

int main(void) {
    int n, a[MAXN];
    if (scanf("%d", &n) != 1 || n < 0 || n > MAXN) { printf("ERROR: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++)
        if (scanf("%d", &a[i]) != 1) { printf("ERROR: bad input\n"); return 1; }

    Node *root = build(a, n);
    if (!root) { printf("Empty tree: symmetric = YES, diameter = 0\n"); return 0; }

    printf("Symmetric : %s\n", isMirror(root->left, root->right) ? "YES" : "NO");
    int h = height(root);
    printf("Height    : %d level(s)\n", h);
    printf("Diameter  : %d edge(s), %d node(s) on the longest path\n", best, best + 1);
    printf("Level sums:\n");
    levelSums(root);
    destroy(root);
    return 0;
}

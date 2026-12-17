/*
 * P14 : Merging Two Hospitals' Patient Queues with Leftist Trees
 *                                                  (Topic: Leftist trees)
 * Input : n1 and n1 urgency values (hospital A), n2 and n2 values (hospital B).
 * Smaller value = more urgent.  Each hospital's leftist tree is built with the
 * O(n) "queue of singleton trees" method, the two trees are merged in
 * O(log n), the leftist property is verified, and finally patients are served
 * in order of urgency (heap sort).
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXN 200

typedef struct Node {
    int key, s;
    struct Node *left, *right;
} Node;

static int sval(Node *t) { return t ? t->s : 0; }
static Node *newNode(int k) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = k; n->s = 1; n->left = n->right = NULL;
    return n;
}

static Node *merge(Node *a, Node *b) {
    if (!a) return b;
    if (!b) return a;
    if (a->key > b->key) { Node *t = a; a = b; b = t; }
    a->right = merge(a->right, b);
    if (sval(a->left) < sval(a->right)) { Node *t = a->left; a->left = a->right; a->right = t; }
    a->s = sval(a->right) + 1;
    return a;
}

/* O(n) build: put n singleton trees in a queue, repeatedly merge the first two */
static Node *buildLinear(const int a[], int n) {
    if (n == 0) return NULL;
    Node *q[MAXN + 1];
    int front = 0, rear = 0, count = 0;
    for (int i = 0; i < n; i++) { q[rear] = newNode(a[i]); rear = (rear + 1) % (MAXN + 1); count++; }
    while (count > 1) {
        Node *x = q[front]; front = (front + 1) % (MAXN + 1);
        Node *y = q[front]; front = (front + 1) % (MAXN + 1);
        count -= 2;
        q[rear] = merge(x, y); rear = (rear + 1) % (MAXN + 1); count++;
    }
    return q[front];
}

/* verifies heap order, correct s-values and s(left) >= s(right) */
static int isLeftist(Node *t) {
    if (!t) return 1;
    if (t->left  && t->left->key  < t->key) return 0;
    if (t->right && t->right->key < t->key) return 0;
    if (sval(t->left) < sval(t->right)) return 0;
    if (t->s != sval(t->right) + 1) return 0;
    return isLeftist(t->left) && isLeftist(t->right);
}

static void show(Node *t, int depth) {
    if (!t) return;
    show(t->right, depth + 1);
    printf("%*s%d(s=%d)\n", depth * 6, "", t->key, t->s);
    show(t->left, depth + 1);
}
static void destroy(Node *t) { if (t) { destroy(t->left); destroy(t->right); free(t); } }

static int readList(int a[]) {
    int n;
    if (scanf("%d", &n) != 1 || n < 0 || n > MAXN) return -1;
    for (int i = 0; i < n; i++) if (scanf("%d", &a[i]) != 1) return -1;
    return n;
}

int main(void) {
    int a[MAXN], b[MAXN];
    int n1 = readList(a);
    int n2 = n1 < 0 ? -1 : readList(b);
    if (n1 < 0 || n2 < 0) { printf("ERROR: invalid input\n"); return 1; }

    Node *A = buildLinear(a, n1), *B = buildLinear(b, n2);
    printf("Hospital A tree (%d patients):\n", n1); if (A) show(A, 0); else printf("(empty)\n");
    printf("Hospital B tree (%d patients):\n", n2); if (B) show(B, 0); else printf("(empty)\n");

    Node *M = merge(A, B);
    printf("Merged tree (%d patients):\n", n1 + n2);
    if (M) show(M, 0); else printf("(empty)\n");
    printf("Leftist property valid: %s\n", isLeftist(M) ? "YES" : "NO");
    if (M) printf("Root = %d, s(root) = %d\n", M->key, M->s);

    printf("Service order:");
    if (!M) printf(" (nobody)");
    while (M) {
        Node *old = M;
        printf(" %d", old->key);
        M = merge(old->left, old->right);
        free(old);
    }
    printf("\n");
    destroy(M);
    return 0;
}

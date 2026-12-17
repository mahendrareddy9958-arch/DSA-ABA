/*
 * P13 : Server Task Scheduler using a LEFTIST (min) HEAP   (Topic: Leftist trees)
 * Input : m, then m commands
 *    I p name   schedule task 'name' with priority p (smaller = more urgent)
 *    E          execute (extract) the most urgent task
 *    T          show the most urgent task without removing it
 *    S          show the tree (rotated 90 degrees: right subtree on top)
 * s(x) = shortest distance from x to a node with fewer than two children;
 * s(NULL) = 0.  Leftist property: s(left) >= s(right).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int key;
    char name[24];
    int s;
    struct Node *left, *right;
} Node;

static int sval(Node *t) { return t ? t->s : 0; }

static Node *newNode(int key, const char *name) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = key;
    strncpy(n->name, name, 23); n->name[23] = '\0';
    n->s = 1; n->left = n->right = NULL;
    return n;
}

static Node *merge(Node *a, Node *b) {
    if (!a) return b;
    if (!b) return a;
    if (a->key > b->key) { Node *t = a; a = b; b = t; }     /* a has smaller root */
    a->right = merge(a->right, b);                           /* go down right path */
    if (sval(a->left) < sval(a->right)) {                    /* restore leftist property */
        Node *t = a->left; a->left = a->right; a->right = t;
    }
    a->s = sval(a->right) + 1;
    return a;
}

static void show(Node *t, int depth) {
    if (!t) return;
    show(t->right, depth + 1);
    printf("%*s%d:%s(s=%d)\n", depth * 6, "", t->key, t->name, t->s);
    show(t->left, depth + 1);
}
static void destroy(Node *t) { if (t) { destroy(t->left); destroy(t->right); free(t); } }

int main(void) {
    int m, size = 0;
    Node *root = NULL;
    if (scanf("%d", &m) != 1) { printf("ERROR: missing command count\n"); return 1; }
    while (m--) {
        char c;
        if (scanf(" %c", &c) != 1) break;
        if (c == 'I') {
            int p; char name[64];
            scanf("%d %63s", &p, name);
            root = merge(root, newNode(p, name));
            size++;
            printf("Scheduled [%d] %s (pending: %d)\n", p, name, size);
        } else if (c == 'E') {
            if (!root) { printf("No pending tasks\n"); continue; }
            Node *old = root;
            printf("Executing [%d] %s\n", old->key, old->name);
            root = merge(old->left, old->right);
            free(old); size--;
        } else if (c == 'T') {
            if (!root) printf("No pending tasks\n");
            else printf("Next task: [%d] %s\n", root->key, root->name);
        } else if (c == 'S') {
            if (!root) printf("(empty)\n"); else show(root, 0);
        } else printf("Unknown command '%c'\n", c);
    }
    destroy(root);
    return 0;
}

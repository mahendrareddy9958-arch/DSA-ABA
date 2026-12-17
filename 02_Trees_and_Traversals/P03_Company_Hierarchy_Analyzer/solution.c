/*
 * P03 : Company Hierarchy Analyzer           (Topic: Trees & traversals)
 * A company chart is given in LEVEL ORDER (-1 = no employee in that slot).
 * Build the binary tree, then print all four traversals, height, number of
 * leaves (employees with no reports) and every root-to-leaf reporting chain.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXN 200

typedef struct Node {
    int id;
    struct Node *left, *right;
} Node;

static Node *newNode(int id) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->id = id; n->left = n->right = NULL;
    return n;
}

/* Build the tree from level-order array using a queue of node pointers */
static Node *build(const int a[], int n) {
    if (n == 0 || a[0] == -1) return NULL;
    Node *root = newNode(a[0]);
    Node *queue[MAXN];
    int front = 0, rear = 0, i = 1;
    queue[rear++] = root;
    while (front < rear && i < n) {
        Node *cur = queue[front++];
        if (i < n) {
            if (a[i] != -1) { cur->left = newNode(a[i]); queue[rear++] = cur->left; }
            i++;
        }
        if (i < n) {
            if (a[i] != -1) { cur->right = newNode(a[i]); queue[rear++] = cur->right; }
            i++;
        }
    }
    return root;
}

static void preorder(Node *t)  { if (t) { printf("%d ", t->id); preorder(t->left); preorder(t->right); } }
static void inorder(Node *t)   { if (t) { inorder(t->left); printf("%d ", t->id); inorder(t->right); } }
static void postorder(Node *t) { if (t) { postorder(t->left); postorder(t->right); printf("%d ", t->id); } }

static void levelorder(Node *root) {
    if (!root) return;
    Node *queue[MAXN];
    int front = 0, rear = 0, level = 0;
    queue[rear++] = root;
    while (front < rear) {
        int cnt = rear - front;
        printf("  Level %d: ", level++);
        while (cnt--) {
            Node *c = queue[front++];
            printf("%d ", c->id);
            if (c->left)  queue[rear++] = c->left;
            if (c->right) queue[rear++] = c->right;
        }
        printf("\n");
    }
}

static int height(Node *t) {                 /* height counted in levels */
    if (!t) return 0;
    int l = height(t->left), r = height(t->right);
    return 1 + (l > r ? l : r);
}
static int countLeaves(Node *t) {
    if (!t) return 0;
    if (!t->left && !t->right) return 1;
    return countLeaves(t->left) + countLeaves(t->right);
}
static int countNodes(Node *t) { return t ? 1 + countNodes(t->left) + countNodes(t->right) : 0; }

static void paths(Node *t, int path[], int len) {
    if (!t) return;
    path[len++] = t->id;
    if (!t->left && !t->right) {
        printf("  ");
        for (int i = 0; i < len; i++) printf(i ? " -> %d" : "%d", path[i]);
        printf("\n");
        return;
    }
    paths(t->left, path, len);
    paths(t->right, path, len);
}
static void destroy(Node *t) { if (t) { destroy(t->left); destroy(t->right); free(t); } }

int main(void) {
    int n, a[MAXN];
    if (scanf("%d", &n) != 1 || n < 0 || n > MAXN) { printf("ERROR: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++)
        if (scanf("%d", &a[i]) != 1) { printf("ERROR: bad input\n"); return 1; }

    Node *root = build(a, n);
    if (!root) { printf("Empty hierarchy\n"); return 0; }

    printf("Preorder   : "); preorder(root);  printf("\n");
    printf("Inorder    : "); inorder(root);   printf("\n");
    printf("Postorder  : "); postorder(root); printf("\n");
    printf("Level order:\n"); levelorder(root);
    printf("Total employees : %d\n", countNodes(root));
    printf("Height (levels) : %d\n", height(root));
    printf("Leaf employees  : %d\n", countLeaves(root));
    printf("Reporting chains (root to leaf):\n");
    int path[MAXN];
    paths(root, path, 0);
    destroy(root);
    return 0;
}

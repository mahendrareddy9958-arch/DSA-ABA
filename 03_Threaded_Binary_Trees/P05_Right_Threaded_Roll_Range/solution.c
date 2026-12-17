/*
 * P05 : Roll-Number Range Lister using a RIGHT-THREADED BST
 *                                          (Topic: Threaded binary trees)
 * Roll numbers are inserted into a BST whose NULL right pointers are replaced
 * by "threads" to the inorder successor. Inorder traversal and range listing
 * then need NO recursion and NO stack.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
    int rthread;      /* 1: 'right' is a thread to inorder successor (may be NULL)
                         0: 'right' is a real right child                       */
} Node;

static Node *newNode(int key) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = key; n->left = NULL; n->right = NULL; n->rthread = 1;
    return n;
}

static Node *insert(Node *root, int key, int *dup) {
    *dup = 0;
    Node *n = newNode(key);
    if (!root) return n;
    Node *cur = root;
    for (;;) {
        if (key == cur->key) { *dup = 1; free(n); return root; }
        if (key < cur->key) {
            if (cur->left) cur = cur->left;
            else {                      /* new node's successor is cur */
                n->right = cur; n->rthread = 1;
                cur->left = n;
                break;
            }
        } else {
            if (!cur->rthread) cur = cur->right;
            else {                      /* inherit cur's old successor thread */
                n->right = cur->right; n->rthread = 1;
                cur->right = n; cur->rthread = 0;
                break;
            }
        }
    }
    return root;
}

static Node *leftmost(Node *p) { while (p && p->left) p = p->left; return p; }

static Node *successor(Node *p) {
    if (p->rthread) return p->right;      /* follow the thread */
    return leftmost(p->right);            /* else leftmost of right subtree */
}

static void destroy(Node *p) {            /* free using the same threaded walk */
    Node *cur = leftmost(p);
    while (cur) { Node *nx = successor(cur); free(cur); cur = nx; }
}

int main(void) {
    int n, L, R;
    if (scanf("%d", &n) != 1 || n < 1) { printf("ERROR: invalid n\n"); return 1; }
    Node *root = NULL;
    int stored = 0;
    for (int i = 0; i < n; i++) {
        int k, dup;
        if (scanf("%d", &k) != 1) { printf("ERROR: bad input\n"); return 1; }
        root = insert(root, k, &dup);
        if (dup) printf("Duplicate roll number %d ignored\n", k);
        else stored++;
    }
    if (scanf("%d %d", &L, &R) != 2) { printf("ERROR: range missing\n"); return 1; }

    printf("Inorder (via threads): ");
    for (Node *p = leftmost(root); p; p = successor(p)) printf("%d ", p->key);
    printf("\n");

    printf("Thread table (node -> inorder successor):\n");
    for (Node *p = leftmost(root); p; p = successor(p)) {
        Node *s = successor(p);
        if (s) printf("  %d -> %d%s\n", p->key, s->key, p->rthread ? "  [thread]" : "");
        else   printf("  %d -> NULL (largest)\n", p->key);
    }

    /* locate the smallest key >= L, then just follow threads */
    Node *p = root, *cand = NULL;
    while (p) {
        if (p->key >= L) { cand = p; p = p->left; }
        else p = p->rthread ? NULL : p->right;
    }
    printf("Roll numbers in [%d, %d]: ", L, R);
    int cnt = 0;
    for (p = cand; p && p->key <= R; p = successor(p)) { printf("%d ", p->key); cnt++; }
    if (cnt == 0) printf("(none)");
    printf("\nCount = %d of %d stored\n", cnt, stored);
    destroy(root);
    return 0;
}

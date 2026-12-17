/*
 * P07 : Library Book-ID Manager using a BST      (Topic: Binary Search Trees)
 * Input : m, then m commands
 *    I x  insert book id x      D x  delete book id x     S x  search (shows depth)
 *    K k  k-th smallest id      H    height of the tree    M    minimum and maximum
 *    P    print inorder / preorder / postorder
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

static Node *insert(Node *r, int k, int *ok) {
    if (!r) { *ok = 1; return newNode(k); }
    if (k < r->key)      r->left  = insert(r->left,  k, ok);
    else if (k > r->key) r->right = insert(r->right, k, ok);
    else                 *ok = 0;                    /* duplicate */
    return r;
}

static Node *minNode(Node *r) { while (r && r->left)  r = r->left;  return r; }
static Node *maxNode(Node *r) { while (r && r->right) r = r->right; return r; }

static Node *deleteNode(Node *r, int k, int *ok) {
    if (!r) { *ok = 0; return NULL; }
    if (k < r->key)      r->left  = deleteNode(r->left,  k, ok);
    else if (k > r->key) r->right = deleteNode(r->right, k, ok);
    else {
        *ok = 1;
        if (!r->left)  { Node *t = r->right; free(r); return t; }   /* 0 or 1 child */
        if (!r->right) { Node *t = r->left;  free(r); return t; }
        Node *s = minNode(r->right);                                 /* 2 children   */
        r->key = s->key;
        int dummy;
        r->right = deleteNode(r->right, s->key, &dummy);
    }
    return r;
}

static int depthOf(Node *r, int k) {                 /* -1 if absent */
    int d = 0;
    while (r) {
        if (k == r->key) return d;
        r = (k < r->key) ? r->left : r->right;
        d++;
    }
    return -1;
}
static int height(Node *r) {
    if (!r) return 0;
    int l = height(r->left), rr = height(r->right);
    return 1 + (l > rr ? l : rr);
}

static int counter, answer, found;
static void kth(Node *r, int k) {
    if (!r || found) return;
    kth(r->left, k);
    if (!found && ++counter == k) { answer = r->key; found = 1; return; }
    kth(r->right, k);
}

static void inorder(Node *r)   { if (r) { inorder(r->left);  printf("%d ", r->key); inorder(r->right); } }
static void preorder(Node *r)  { if (r) { printf("%d ", r->key); preorder(r->left);  preorder(r->right); } }
static void postorder(Node *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->key); } }
static void destroy(Node *r)   { if (r) { destroy(r->left); destroy(r->right); free(r); } }

int main(void) {
    int m;
    Node *root = NULL;
    if (scanf("%d", &m) != 1) { printf("ERROR: missing command count\n"); return 1; }
    while (m--) {
        char c;
        int x, ok;
        if (scanf(" %c", &c) != 1) break;
        switch (c) {
        case 'I':
            scanf("%d", &x);
            root = insert(root, x, &ok);
            printf(ok ? "Inserted %d\n" : "Duplicate %d ignored\n", x);
            break;
        case 'D':
            scanf("%d", &x);
            root = deleteNode(root, x, &ok);
            printf(ok ? "Deleted %d\n" : "Cannot delete %d: not found\n", x);
            break;
        case 'S':
            scanf("%d", &x);
            { int d = depthOf(root, x);
              if (d < 0) printf("Search %d: not found\n", x);
              else       printf("Search %d: found at depth %d\n", x, d); }
            break;
        case 'K':
            scanf("%d", &x);
            counter = 0; found = 0; kth(root, x);
            if (found) printf("%d-th smallest id = %d\n", x, answer);
            else       printf("%d-th smallest id does not exist\n", x);
            break;
        case 'H':
            printf("Height = %d\n", height(root));
            break;
        case 'M':
            if (!root) printf("Tree is empty\n");
            else printf("Min = %d, Max = %d\n", minNode(root)->key, maxNode(root)->key);
            break;
        case 'P':
            if (!root) { printf("Tree is empty\n"); break; }
            printf("Inorder  : "); inorder(root);   printf("\n");
            printf("Preorder : "); preorder(root);  printf("\n");
            printf("Postorder: "); postorder(root); printf("\n");
            break;
        default:
            printf("Unknown command '%c'\n", c);
        }
    }
    destroy(root);
    return 0;
}

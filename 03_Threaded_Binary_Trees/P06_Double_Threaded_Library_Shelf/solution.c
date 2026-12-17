/*
 * P06 : Library Shelf with a DOUBLE (FULLY) THREADED BST   (Topic: Threaded trees)
 * Accession numbers are kept in a BST with both left and right threads and a
 * dummy HEAD node. We print the shelf in ascending and descending order and
 * answer "next book / previous book" queries without recursion or a stack.
 *
 * Head-node convention:  head->left  = root  (lthread = 1 if the tree is empty)
 *                        head->right = head  (rthread = 1)
 * Leftmost node's left thread and rightmost node's right thread point to head.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
    int lthread, rthread;               /* 1 = thread, 0 = real child */
} Node;

static Node *newNode(int key) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->key = key; n->left = n->right = NULL; n->lthread = n->rthread = 1;
    return n;
}

static Node *makeHead(void) {
    Node *h = newNode(0);
    h->left = h; h->lthread = 1;
    h->right = h; h->rthread = 1;
    return h;
}

static int insert(Node *head, int key) {            /* returns 0 on duplicate */
    Node *n = newNode(key);
    if (head->lthread) {                            /* empty tree */
        n->left = head; n->right = head;
        head->left = n; head->lthread = 0;
        return 1;
    }
    Node *cur = head->left;
    for (;;) {
        if (key == cur->key) { free(n); return 0; }
        if (key < cur->key) {
            if (!cur->lthread) cur = cur->left;
            else {
                n->left = cur->left;  n->lthread = 1;   /* predecessor */
                n->right = cur;       n->rthread = 1;   /* successor   */
                cur->left = n;        cur->lthread = 0;
                return 1;
            }
        } else {
            if (!cur->rthread) cur = cur->right;
            else {
                n->right = cur->right; n->rthread = 1;
                n->left = cur;         n->lthread = 1;
                cur->right = n;        cur->rthread = 0;
                return 1;
            }
        }
    }
}

static Node *successor(Node *p) {
    Node *q = p->right;
    if (!p->rthread) while (!q->lthread) q = q->left;
    return q;
}
static Node *predecessor(Node *p) {
    Node *q = p->left;
    if (!p->lthread) while (!q->rthread) q = q->right;
    return q;
}
static Node *first(Node *head) {                    /* smallest key */
    if (head->lthread) return head;
    Node *p = head->left;
    while (!p->lthread) p = p->left;
    return p;
}
static Node *search(Node *head, int key) {
    if (head->lthread) return NULL;
    Node *cur = head->left;
    for (;;) {
        if (key == cur->key) return cur;
        if (key < cur->key) { if (cur->lthread) return NULL; cur = cur->left; }
        else                { if (cur->rthread) return NULL; cur = cur->right; }
    }
}
static void destroy(Node *head) {
    Node *p = first(head);
    while (p != head) { Node *nx = successor(p); free(p); p = nx; }
    free(head);
}

int main(void) {
    int n, q;
    if (scanf("%d", &n) != 1 || n < 1) { printf("ERROR: invalid n\n"); return 1; }
    Node *head = makeHead();
    for (int i = 0; i < n; i++) {
        int k;
        if (scanf("%d", &k) != 1) { printf("ERROR: bad input\n"); return 1; }
        if (!insert(head, k)) printf("Duplicate accession number %d ignored\n", k);
    }

    printf("Ascending : ");
    for (Node *p = first(head); p != head; p = successor(p)) printf("%d ", p->key);
    printf("\nDescending: ");
    for (Node *p = predecessor(head); p != head; p = predecessor(p)) printf("%d ", p->key);
    printf("\n");

    if (scanf("%d", &q) != 1) q = 0;
    while (q--) {
        int k;
        if (scanf("%d", &k) != 1) break;
        Node *p = search(head, k);
        if (!p) { printf("Query %d: not on the shelf\n", k); continue; }
        Node *s = successor(p), *pr = predecessor(p);
        printf("Query %d: previous = ", k);
        if (pr == head) printf("NONE"); else printf("%d", pr->key);
        printf(", next = ");
        if (s == head) printf("NONE"); else printf("%d", s->key);
        printf("\n");
    }
    destroy(head);
    return 0;
}

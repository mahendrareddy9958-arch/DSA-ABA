# P06 - Library Shelf using a Double (Fully) Threaded BST

**Topic:** Threaded Binary Trees  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A library keeps accession numbers in a **fully threaded BST** with a dummy head node. Print the shelf in ascending **and** descending order using only threads, then answer queries of the form *'which book comes immediately before and after accession number k?'*

## 2. Input Format
Line 1: `n`; Line 2: `n` accession numbers
Line 3: `q`; Line 4: `q` query numbers

## 3. Output Format
Ascending list, descending list, and `previous` / `next` for each query (`NONE` when absent, or 'not on the shelf').

## 4. Algorithm
**Node:** `key, left, right, lthread, rthread`. Head node: `head->left` = root, `head->right = head`. The leftmost node's left thread and rightmost node's right thread point to `head`.
**Insert:** as left child of `cur` -> `n.left = cur.left` (predecessor thread), `n.right = cur`; as right child -> `n.right = cur.right`, `n.left = cur`.
**Successor:** `q = p->right`; if it is a real child go to the leftmost node of that subtree.
**Predecessor:** mirror image of successor. Descending order starts at `predecessor(head)`.

## 5. Explanation of the Program
Compared with P05, both NULL pointers are used, so traversal is possible in **both** directions and a predecessor query is as cheap as a successor query. The dummy head removes special cases: an empty tree, the first node and the last node all behave uniformly, and the traversal loop ends when we return to `head`. `search()` stops when it hits a thread (a thread means 'no child here').

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
7
40 20 60 10 30 50 70
4
40 10 70 35
```
**Output**
```text
Ascending : 10 20 30 40 50 60 70 
Descending: 70 60 50 40 30 20 10 
Query 40: previous = 30, next = 50
Query 10: previous = NONE, next = 20
Query 70: previous = 60, next = NONE
Query 35: not on the shelf
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Complete tree, queries 40, 10, 70, 35 | middle / first / last / absent |
| tc2 | Single book | previous = NONE, next = NONE |
| tc3 | Right-skewed tree 1..5 | only right pointers are real |

## 8. Complexity Analysis
- **Time:** Insert and search O(h); successor/predecessor O(h) worst case (O(1) amortised over a full traversal); full traversal O(n).
- **Space:** O(n) + one head node; O(1) extra for traversals.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

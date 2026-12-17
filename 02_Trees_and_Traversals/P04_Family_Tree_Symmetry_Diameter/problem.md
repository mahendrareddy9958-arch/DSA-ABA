# P04 - Family-Tree Symmetry, Diameter and Level Sums

**Topic:** Trees and Tree Traversals  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A genealogy tool stores a binary family tree (level order, `-1` = missing). For a given tree decide whether it is **symmetric** (its left half is the mirror image of its right half), find the **diameter** (number of edges on the longest path between any two nodes - the path need not pass through the root) and print the **sum of values at every level**.

## 2. Input Format
Line 1: `n`
Line 2: `n` integers in level order (`-1` = null)

## 3. Output Format
`Symmetric: YES/NO`, height, diameter (edges and nodes), sum of each level.

## 4. Algorithm
**Symmetry:** `isMirror(a, b)` is true if both are NULL, or both exist with equal values and `isMirror(a.left, b.right)` and `isMirror(a.right, b.left)`. Call it on the root's two children.
**Diameter:** in a single post-order pass compute `height()`; at each node the longest path *through* it has `leftHeight + rightHeight` edges - keep the maximum in a global.
**Level sums:** level-order traversal, summing the `cnt` nodes of each level.

## 5. Explanation of the Program
The key idea in `height()` is that we get the diameter 'for free' while computing heights - this avoids the naive O(n^2) approach of computing the height of both subtrees for every node. Symmetry compares *crossed* children, which is what distinguishes a mirror check from an equality check. Test `tc2` shows two subtrees that have the same shape but their children sit on the **same** side, so the tree is not symmetric.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
7
1 2 2 3 4 4 3
```
**Output**
```text
Symmetric : YES
Height    : 3 level(s)
Diameter  : 4 edge(s), 5 node(s) on the longest path
Level sums:
  Level 0 sum = 1
  Level 1 sum = 4
  Level 2 sum = 14
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Perfect symmetric tree `1 2 2 3 4 4 3` | YES, diameter 4 |
| tc2 | Both subtrees have a right child only | NO |
| tc3 | BST-like tree, asymmetric | NO, diameter 4 (1-3-5-8-9) |
| tc4 | Empty tree | symmetric, diameter 0 |

## 8. Complexity Analysis
- **Time:** O(n) for the build, the symmetry test, the height/diameter pass and the level sums.
- **Space:** O(n) for nodes and queue; O(h) recursion.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

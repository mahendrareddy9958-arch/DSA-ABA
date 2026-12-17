# P03 - Company Hierarchy Analyzer

**Topic:** Trees and Tree Traversals  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A company's reporting chart is a binary tree: every manager has at most two direct reports. The HR system exports the chart in **level order** where `-1` marks an empty position. Build the tree and print the preorder, inorder, postorder and level-order listings, the total number of employees, the height, the number of leaf employees (no reports) and every root-to-leaf reporting chain.

## 2. Input Format
Line 1: `n` (number of tokens)
Line 2: `n` integers in level order, `-1` = no employee

## 3. Output Format
Four traversals, level-by-level listing, counts, height and all reporting chains.

## 4. Algorithm
**Build:** keep a queue of nodes whose children are not yet filled. Take the next node from the queue, read the next two tokens as its left and right child (skip `-1`), enqueue the created children.
**Traversals:** recursive preorder (N-L-R), inorder (L-N-R), postorder (L-R-N); level order with a queue processed one level at a time (`cnt = rear - front`).
**Height:** `1 + max(height(left), height(right))`. **Leaves:** nodes with no child.
**Paths:** DFS carrying a `path[]` array; print it whenever a leaf is reached.

## 5. Explanation of the Program
The level-order input format means the tree can be reconstructed with the same queue technique that is used for level-order traversal. In `levelorder` the inner `while (cnt--)` loop processes exactly the nodes of the current level, which lets us print level numbers. `paths` demonstrates backtracking: `len` is passed by value so the path automatically 'shrinks' when the recursion returns. `destroy` frees nodes in postorder to avoid memory leaks.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
9
1 2 3 4 5 -1 6 -1 -1
```
**Output**
```text
Preorder   : 1 2 4 5 3 6 
Inorder    : 4 2 5 1 3 6 
Postorder  : 4 5 2 6 3 1 
Level order:
  Level 0: 1 
  Level 1: 2 3 
  Level 2: 4 5 6 
Total employees : 6
Height (levels) : 3
Leaf employees  : 3
Reporting chains (root to leaf):
  1 -> 2 -> 4
  1 -> 2 -> 5
  1 -> 3 -> 6
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Tree with a missing child (`-1`) | 3 leaves, height 3 |
| tc2 | Single node | all traversals = 7 |
| tc3 | Root is `-1` | Empty hierarchy |
| tc4 | Complete tree of 7 nodes | 4 leaves, 4 chains |

## 8. Complexity Analysis
- **Time:** O(n) for building and for each traversal; the path listing is O(L * h) where L = leaves and h = height (output size).
- **Space:** O(n) for the tree and queue, O(h) recursion stack.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

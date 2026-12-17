# P05 - Roll-Number Range Lister using a Right-Threaded BST

**Topic:** Threaded Binary Trees  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
An exam cell stores student roll numbers in a **right-threaded binary search tree**. Build the tree from the given roll numbers (ignore duplicates), print the inorder sequence **without recursion or an explicit stack**, show which pointers are threads, and list all roll numbers lying in a given range `[L, R]`.

## 2. Input Format
Line 1: `n`
Line 2: `n` roll numbers
Line 3: `L R`

## 3. Output Format
Duplicate warnings, inorder list, thread table (node -> successor), roll numbers in `[L,R]` and their count.

## 4. Algorithm
**Node:** `key, left, right, rthread`. If `rthread = 1`, `right` is a thread to the inorder successor (NULL for the largest key); if 0 it is a real right child.
**Insert:** walk down as in a normal BST. If the new node becomes a *left* child of `cur`, its successor is `cur`. If it becomes a *right* child, it inherits `cur`'s old thread and `cur->rthread = 0`.
**Successor(p):** if `rthread` -> `p->right`; else the leftmost node of the right subtree.
**Range:** descend to find the smallest key `>= L`, then follow successors while `key <= R`.

## 5. Explanation of the Program
A normal BST wastes the NULL right pointers of all nodes that have no right child. Threading reuses them, so the next node in sorted order can be reached in O(1) amortised time without a stack. `successor()` is the only function needed for traversal, range listing and even `destroy()` (freeing is done by walking threads while remembering the next node first). The thread table makes the structure visible, which is useful for the report.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
8
50 30 70 20 40 60 80 30
35 65
```
**Output**
```text
Duplicate roll number 30 ignored
Inorder (via threads): 20 30 40 50 60 70 80 
Thread table (node -> inorder successor):
  20 -> 30  [thread]
  30 -> 40
  40 -> 50  [thread]
  50 -> 60
  60 -> 70  [thread]
  70 -> 80
  80 -> NULL (largest)
Roll numbers in [35, 65]: 40 50 60 
Count = 3 of 7 stored
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | 50 30 70 20 40 60 80 + duplicate 30, range 35..65 | 40 50 60 |
| tc2 | Single node, range with no match | (none) |
| tc3 | Skewed (descending) input, full range | all 6 keys |

## 8. Complexity Analysis
- **Time:** Insert O(h); inorder traversal O(n); range query O(h + k) with k keys reported. h = height (O(log n) average, O(n) worst case).
- **Space:** O(n) total; O(1) extra space for traversal (no stack, no recursion).

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

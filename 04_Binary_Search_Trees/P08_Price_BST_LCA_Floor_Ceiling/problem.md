# P08 - Product-Price BST: LCA, Floor, Ceiling and Range Sum

**Topic:** Binary Search Trees (BST)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
An e-commerce catalogue stores product prices in a BST. Answer queries: **LCA** of two prices (the deepest price whose subtree contains both), **floor** (largest price `<= x`), **ceiling** (smallest price `>= x`) and the **count and sum** of prices in a range `[a, b]`.

## 2. Input Format
Line 1: `n`; Line 2: `n` prices
Line 3: `q`; then `q` queries: `L a b`, `F x`, `C x`, `R a b`

## 3. Output Format
One line per query; `NONE` when floor/ceiling does not exist; LCA is 'undefined' if a price is absent.

## 4. Algorithm
- **LCA:** start at the root; if both keys are smaller go left, if both larger go right, otherwise the current node is the split point = LCA.
- **Floor:** walk down; if `node.key <= x` remember it and go right, else go left.
- **Ceiling:** symmetric.
- **Range:** recursive inorder with **pruning** - skip the left subtree when `key <= a`, skip the right subtree when `key >= b`.

## 5. Explanation of the Program
All four queries exploit the BST ordering property rather than scanning the whole tree. LCA, floor and ceiling are iterative and use O(1) extra memory. For the range query, pruning means only the nodes on the two boundary paths plus the reported nodes are visited. `contains()` is used first so that LCA of a missing key gives a clear message instead of a wrong answer.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
9
500 300 700 200 400 600 800 350 450
8
L 350 450
L 200 350
L 200 999
F 650
F 100
C 650
C 900
R 300 700
```
**Output**
```text
LCA(350,450) = 400
LCA(200,350) = 300
LCA(200,999): undefined, a price is not in the tree
Floor(650) = 600
Floor(100) = NONE
Ceiling(650) = 700
Ceiling(900) = NONE
Range [300,700]: count = 7, sum = 3300
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | 9-node tree, 8 mixed queries | LCA 400/300, floor 600, ceiling 700, range count 7 sum 3300 |
| tc2 | Single-node tree | LCA(42,42)=42, ceiling none |

## 8. Complexity Analysis
- **Time:** LCA, floor, ceiling O(h); range query O(h + k).
- **Space:** O(n) for the tree; O(1) extra for LCA/floor/ceiling, O(h) stack for range.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

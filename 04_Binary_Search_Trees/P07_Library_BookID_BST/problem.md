# P07 - Library Book-ID Manager using a BST

**Topic:** Binary Search Trees (BST)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
Implement a command-driven BST to manage book IDs. Supported commands: insert (`I x`), delete (`D x`), search with depth (`S x`), k-th smallest (`K k`), height (`H`), min/max (`M`) and print three traversals (`P`). Duplicate IDs must be rejected.

## 2. Input Format
Line 1: `m` (number of commands)
Next m lines: a command letter followed by its argument(s)

## 3. Output Format
One response line per command.

## 4. Algorithm
- **Insert:** recurse left/right; report duplicate if equal.
- **Delete:** (1) leaf -> remove, (2) one child -> replace by child, (3) two children -> copy the **inorder successor** (minimum of right subtree) into the node and delete that successor.
- **Search:** iterative walk counting depth.
- **K-th smallest:** inorder traversal with a counter; stop when counter = k.
- **Height / min / max / traversals:** standard.

## 5. Explanation of the Program
`insert` and `deleteNode` return the (possibly new) subtree root, so parent pointers are updated automatically by `r->left = insert(r->left, ...)`. An `ok` flag is passed by pointer to report success or failure without a second search. The k-th smallest function exploits the fact that **inorder traversal of a BST is sorted**, and uses a `found` flag to stop early. Test `tc3` exercises both the one-child and two-child deletion cases, including deletion of the root.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
14
I 50
I 30
I 70
I 20
I 40
I 60
I 80
I 30
P
S 60
K 3
D 50
P
H
```
**Output**
```text
Inserted 50
Inserted 30
Inserted 70
Inserted 20
Inserted 40
Inserted 60
Inserted 80
Duplicate 30 ignored
Inorder  : 20 30 40 50 60 70 80 
Preorder : 50 30 20 40 70 60 80 
Postorder: 20 40 30 60 80 70 50 
Search 60: found at depth 2
3-th smallest id = 40
Deleted 50
Inorder  : 20 30 40 60 70 80 
Preorder : 60 30 20 40 70 80 
Postorder: 20 40 30 80 70 60 
Height = 3
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Build, duplicate, traversals, search, k-th, delete root | preorder changes to 60 30 20 40 70 80 |
| tc2 | Operations on an empty tree | 'Tree is empty', not found messages |
| tc3 | Delete node with two children and the root | final inorder 5 12 18 |

## 8. Complexity Analysis
- **Time:** Insert/search/delete O(h); k-th smallest O(h + k); height and traversals O(n). h = O(log n) for balanced input, O(n) worst case.
- **Space:** O(n) for nodes; O(h) recursion stack.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

# P13 - Server Task Scheduler using a Leftist Min-Heap

**Topic:** Leftist Trees  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A server runs the most urgent task first (smaller number = higher priority). Tasks arrive and are completed at random times. Implement the scheduler with a **leftist min-heap** supporting: schedule a task (`I p name`), execute the most urgent task (`E`), peek (`T`), and display the heap structure (`S`) with the s-value of every node.

## 2. Input Format
Line 1: `m`
Next m lines: `I priority name`, `E`, `T` or `S`

## 3. Output Format
A response per command; `S` prints the tree rotated 90 degrees (right subtree above, left below, depth shown by indentation).

## 4. Algorithm
**s-value:** `s(NULL) = 0`, `s(x) = s(right(x)) + 1`. **Leftist property:** `s(left) >= s(right)` and parent key <= child keys.
**merge(a, b):** if either is empty return the other; make `a` the tree with the smaller root; `a.right = merge(a.right, b)`; if `s(a.left) < s(a.right)` swap the children; update `s(a)`.
**Insert** = merge with a one-node tree. **Delete-min** = merge(root.left, root.right).

## 5. Explanation of the Program
All operations are built on a single `merge`, which only walks down the **right** paths of both trees. The leftist property keeps the right path short (at most log2(n+1) nodes), so merge is logarithmic even though the tree may lean heavily to the left. `tc3` inserts equal priorities - the output shows that equal keys keep a valid leftist shape and are served in a deterministic order. Memory is freed when a node is extracted and at program exit.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
11
I 5 backup
I 2 fix_server
I 8 send_mail
I 1 patch_kernel
I 4 index_db
S
T
E
E
S
E
```
**Output**
```text
Scheduled [5] backup (pending: 1)
Scheduled [2] fix_server (pending: 2)
Scheduled [8] send_mail (pending: 3)
Scheduled [1] patch_kernel (pending: 4)
Scheduled [4] index_db (pending: 5)
      4:index_db(s=1)
1:patch_kernel(s=2)
            8:send_mail(s=1)
      2:fix_server(s=2)
            5:backup(s=1)
Next task: [1] patch_kernel
Executing [1] patch_kernel
Executing [2] fix_server
      5:backup(s=1)
4:index_db(s=2)
      8:send_mail(s=1)
Executing [4] index_db
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | 5 tasks, peek, extract twice, display | urgent task patch_kernel (1) then fix_server (2) |
| tc2 | Extract/peek/show on empty heap | 'No pending tasks', '(empty)' |
| tc3 | All priorities equal | FIFO-like deterministic order a, b, c, d |

## 8. Complexity Analysis
- **Time:** Merge, insert and delete-min: O(log n) worst case. Peek: O(1).
- **Space:** O(n) for the nodes; O(log n) recursion depth for merge.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

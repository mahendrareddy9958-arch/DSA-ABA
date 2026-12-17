# P14 - Merging Two Hospitals' Patient Queues with Leftist Trees

**Topic:** Leftist Trees  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
Two hospitals each hold a list of patients with urgency values (smaller = more urgent). During a disaster the hospitals pool their patients. Build a leftist tree for each hospital, **merge** the two trees, verify that the result is still a valid leftist tree, and print the order in which patients will be treated (repeated delete-min = heap sort).

## 2. Input Format
Line 1: `n1` followed by `n1` urgency values (Hospital A)
Next: `n2` followed by `n2` urgency values (Hospital B)

## 3. Output Format
Both trees, the merged tree, validity check, root and its s-value, and the service order.

## 4. Algorithm
1. **Linear-time build:** put every value in a queue as a one-node leftist tree; repeatedly remove the first two trees, merge them and add the result to the back, until one tree remains.
2. Merge the trees of the two hospitals with `merge()`.
3. `isLeftist()` checks heap order, `s(left) >= s(right)` and `s = s(right) + 1` at every node.
4. Repeat delete-min (merge of the root's children) until the tree is empty.

## 5. Explanation of the Program
Building by inserting one key at a time costs O(n log n), but pairwise merging from a queue costs only O(n) because most merges involve very small trees. The merge of two independent heaps is the main advantage of leftist trees: an ordinary binary heap needs O(n) to merge, a leftist tree needs O(log n). The verification routine is a useful testing tool for the report - it independently confirms the structural invariants. Empty input (`tc3`) and a single empty hospital (`tc2`) are handled without special cases because `merge(NULL, x) = x`.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
5
7 3 9 1 5
4
6 2 8 4
```
**Output**
```text
Hospital A tree (5 patients):
      9(s=1)
1(s=2)
            5(s=1)
      3(s=2)
            7(s=1)
Hospital B tree (4 patients):
      4(s=1)
            8(s=1)
2(s=2)
      6(s=1)
Merged tree (9 patients):
            6(s=1)
      2(s=2)
                  9(s=1)
            4(s=2)
                  8(s=1)
1(s=3)
            5(s=1)
      3(s=2)
            7(s=1)
Leftist property valid: YES
Root = 1, s(root) = 3
Service order: 1 2 3 4 5 6 7 8 9
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | 5 + 4 patients | valid leftist tree, order 1..9 |
| tc2 | Hospital A empty | merged = B |
| tc3 | Both empty | (nobody) |
| tc4 | Negative urgency values | service order -5 -1 0 2 4 |

## 8. Complexity Analysis
- **Time:** Build O(n); merge O(log n); full service order (n delete-mins) O(n log n).
- **Space:** O(n) for nodes; O(n) for the build queue; O(log n) recursion depth.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

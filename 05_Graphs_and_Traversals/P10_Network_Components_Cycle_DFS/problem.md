# P10 - Campus Network: Components and Cycle Detection using DFS

**Topic:** Graphs and Graph Traversals (DFS)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A campus has `n` computers connected by `m` network cables (two-way; two computers may even be joined by several cables, and a faulty cable may loop back to the same computer). Using **DFS** find (1) the connected components, (2) whether the cabling contains a loop, and (3) how many cables are redundant, i.e. how many could be removed while keeping every component connected.

## 2. Input Format
Line 1: `n m`
Next m lines: `u v` (computers numbered 0 .. n-1)

## 3. Output Format
Each component in DFS order, number of components, `Cable loop present`, and redundant cables.

## 4. Algorithm
1. Build an **adjacency list**; each arc stores `(to, edgeId)`; both directions share the same `edgeId`.
2. For every unvisited vertex start a DFS - each start is a new component.
3. In `dfs(u, parentEdge)`: for each arc `(v, id)` with `id != parentEdge`: if `v` is already visited -> cycle found; else recurse.
4. Redundant cables = `m - n + c` (cyclomatic number; a forest has exactly `n - c` edges).

## 5. Explanation of the Program
Skipping the **edge id** of the cable we arrived by (instead of skipping the parent *vertex*) makes the algorithm correct for parallel cables: two cables between the same pair form a cycle (`tc3`) even though the neighbour is the parent. A self-loop (`5 5` in `tc1`) is stored once and immediately finds a visited vertex. Tail insertion keeps neighbours in input order so the DFS order is predictable for testing.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
7 5
0 1
1 2
0 2
3 4
5 5
```
**Output**
```text
Component 1 (DFS order): 0 1 2
Component 2 (DFS order): 3 4
Component 3 (DFS order): 5
Component 4 (DFS order): 6
Number of connected components: 4
Cable loop present: YES
Redundant cables (m - n + components): 2
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Triangle + edge + self-loop + isolated vertex | 4 components, loop YES, redundant 2 |
| tc2 | Simple path | no loop, redundant 0 |
| tc3 | Two parallel cables | loop YES |
| tc4 | Vertex out of range | error message |

## 8. Complexity Analysis
- **Time:** O(V + E) for the DFS over all components.
- **Space:** O(V + E) for the adjacency list; O(V) recursion stack.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

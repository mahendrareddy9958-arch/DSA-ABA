# P09 - Metro Route Finder (Fewest Stops) using BFS

**Topic:** Graphs and Graph Traversals (BFS)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A metro network has `n` stations connected by two-way tracks. Given a source and a destination station, find the route with the **fewest stops** and print it. Also print the BFS visiting order and the stations grouped by their number of stops from the source. If the destination cannot be reached, say so.

## 2. Input Format
Line 1: `n m`
Line 2: `n` station names
Next m lines: `A B` (track between A and B)
Last line: `source destination`

## 3. Output Format
BFS order, stations grouped by distance, and the shortest route with the hop count.

## 4. Algorithm
1. Store the graph in an **adjacency matrix** (undirected).
2. `dist[] = -1`; set `dist[src] = 0` and enqueue `src`.
3. Dequeue `u`; for every neighbour `v` with `dist[v] == -1` set `dist[v] = dist[u] + 1`, `parent[v] = u`, enqueue `v`.
4. If `dist[dst] == -1` there is no route; otherwise follow `parent[]` from `dst` back to `src` and print it reversed.

## 5. Explanation of the Program
BFS explores stations in increasing distance, so the first time a station is reached is via a route with the fewest hops (true for unweighted graphs). `dist[]` doubles as the *visited* array. `parent[]` stores the BFS tree and lets us rebuild the path. Station names are mapped to indices by `find()`, and invalid names are reported rather than causing undefined behaviour. In P10 the same graph idea is implemented with an adjacency **list**, so the report can compare both representations.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
8 9
Majestic Indiranagar Cubbon Vidhana Mantri Jayanagar Lalbagh Yelachenahalli
Majestic Cubbon
Majestic Vidhana
Cubbon Indiranagar
Vidhana Mantri
Mantri Jayanagar
Jayanagar Lalbagh
Indiranagar Mantri
Lalbagh Yelachenahalli
Jayanagar Yelachenahalli
Majestic Yelachenahalli
```
**Output**
```text
BFS order from Majestic: Majestic Cubbon Vidhana Indiranagar Mantri Jayanagar Lalbagh Yelachenahalli
  0 stop(s) away: Majestic
  1 stop(s) away: Cubbon Vidhana
  2 stop(s) away: Indiranagar Mantri
  3 stop(s) away: Jayanagar
  4 stop(s) away: Lalbagh Yelachenahalli
Shortest route (4 hop(s)): Majestic -> Vidhana -> Mantri -> Jayanagar -> Yelachenahalli
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | 8 stations, 9 tracks, Majestic -> Yelachenahalli | 4 hops |
| tc2 | Disconnected stations | No route |
| tc3 | Unknown station name in input | error message |

## 8. Complexity Analysis
- **Time:** O(V^2) with an adjacency matrix (each vertex scans a full row).
- **Space:** O(V^2) for the matrix + O(V) for queue, dist and parent arrays.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

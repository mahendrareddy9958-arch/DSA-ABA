# Data Structures and Applications (BCSPCC313)

### Activity-Based Assignment: Problem Solving Using Data Structures and Algorithms

**Bapuji Institute of Engineering and Technology, Davangere**
Department of Computer Science and Engineering, III Semester
| Sl. No. | Name | USN |
|---------|------|-----|
| 1 | Jeevitha K M | 4BD25CS066 |
| 2 | Krupa H K | 4BD25CS078 |
| 3 | Jyothirmayi V J | 4BZ25CS069 |
| 4 | M S Suryanarayana | 4BZ25CS086 |
| 5 | Mahendra Reddy | 4BZ25CS087 |

## About

This repository contains **14 problems** (2 for each of the 7 topics) solved in C. Every problem includes:

- the problem statement and input/output format
- the algorithm and an explanation of the program
- sample input/output and test cases
- time and space complexity analysis

## Topics and Problems

| # | Topic | Problem | Data structure |
|---|-------|---------|----------------|
| P01 | Stack and Queue | [Mini-Markup Tag Validator](01_Stack_and_Queue/P01_Markup_Tag_Validator/problem.md) | Stack |
| P02 | Stack and Queue | [Round-Robin Answer-Script Evaluation](01_Stack_and_Queue/P02_RoundRobin_Script_Evaluation/problem.md) | Circular queue |
| P03 | Trees and Traversals | [Company Hierarchy Analyzer](02_Trees_and_Traversals/P03_Company_Hierarchy_Analyzer/problem.md) | Binary tree |
| P04 | Trees and Traversals | [Family-Tree Symmetry, Diameter and Level Sums](02_Trees_and_Traversals/P04_Family_Tree_Symmetry_Diameter/problem.md) | Binary tree |
| P05 | Threaded Binary Trees | [Roll-Number Range Lister](03_Threaded_Binary_Trees/P05_Right_Threaded_Roll_Range/problem.md) | Right-threaded BST |
| P06 | Threaded Binary Trees | [Library Shelf (next/previous book)](03_Threaded_Binary_Trees/P06_Double_Threaded_Library_Shelf/problem.md) | Double-threaded BST |
| P07 | Binary Search Trees | [Library Book-ID Manager](04_Binary_Search_Trees/P07_Library_BookID_BST/problem.md) | BST |
| P08 | Binary Search Trees | [Price BST: LCA, Floor, Ceiling, Range Sum](04_Binary_Search_Trees/P08_Price_BST_LCA_Floor_Ceiling/problem.md) | BST |
| P09 | Graphs and Traversals | [Metro Route Finder](05_Graphs_and_Traversals/P09_Metro_Route_BFS/problem.md) | Adjacency matrix, BFS |
| P10 | Graphs and Traversals | [Campus Network Components and Cycle](05_Graphs_and_Traversals/P10_Network_Components_Cycle_DFS/problem.md) | Adjacency list, DFS |
| P11 | Hashing | [Parking-Permit Table](06_Hashing/P11_Parking_Permit_Linear_Probing/problem.md) | Linear probing |
| P12 | Hashing | [Word-Frequency Analyser](06_Hashing/P12_Word_Frequency_Chaining/problem.md) | Separate chaining |
| P13 | Leftist Trees | [Server Task Scheduler](07_Leftist_Trees/P13_Task_Scheduler_Leftist_Heap/problem.md) | Leftist min-heap |
| P14 | Leftist Trees | [Merging Two Hospitals' Queues](07_Leftist_Trees/P14_Merge_Hospital_Queues_Leftist/problem.md) | Leftist trees |

## Repository Structure

```
.
├── README.md
├── run_tests.sh
├── GITHUB_PUSH_GUIDE.md
├── 01_Stack_and_Queue/
│   ├── P01_Markup_Tag_Validator/
│   │   ├── problem.md      # statement, algorithm, explanation, complexity
│   │   ├── solution.c      # C source code
│   │   └── tests/          # tcN.in (input) and tcN.out (expected output)
│   └── P02_RoundRobin_Script_Evaluation/
├── 02_Trees_and_Traversals/
├── 03_Threaded_Binary_Trees/
├── 04_Binary_Search_Trees/
├── 05_Graphs_and_Traversals/
├── 06_Hashing/
└── 07_Leftist_Trees/
```

## How to Run

**Requirements:** `gcc` (any version supporting C99).

Run one program:

```bash
cd 04_Binary_Search_Trees/P07_Library_BookID_BST
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

Run all test cases for all 14 programs:

```bash
chmod +x run_tests.sh
./run_tests.sh
```

Expected result: `Passed: 46   Failed: 0`

## Complexity Summary

| Problem | Time | Space |
|---------|------|-------|
| P01 Tag Validator | O(L) | O(D) |
| P02 Round-Robin | O(n²) sort + O(slices) | O(n) |
| P03 Hierarchy Analyzer | O(n) | O(n) |
| P04 Symmetry and Diameter | O(n) | O(n) |
| P05 Right-Threaded BST | insert O(h), range O(h + k) | O(n) |
| P06 Double-Threaded BST | insert/search O(h), traversal O(n) | O(n) |
| P07 Book-ID BST | O(h) per operation | O(n) |
| P08 LCA / Floor / Ceiling | O(h), range O(h + k) | O(n) |
| P09 Metro BFS | O(V²) | O(V²) |
| P10 Network DFS | O(V + E) | O(V + E) |
| P11 Linear Probing | average O(1), worst O(size) | O(size) |
| P12 Chaining | average O(1) per word | O(D) |
| P13 Leftist Scheduler | O(log n) per operation | O(n) |
| P14 Leftist Merge | build O(n), merge O(log n) | O(n) |

_h = tree height, k = keys reported, L = text length, D = depth or distinct words._

## Learning Outcomes

- Apply stacks and queues to real-world problems such as validation and scheduling.
- Build and traverse binary trees and threaded binary trees.
- Implement BST operations: insertion, deletion, LCA, floor, ceiling and range queries.
- Represent graphs with adjacency matrices and lists, and apply BFS and DFS.
- Resolve collisions using linear probing (with tombstones) and separate chaining.
- Use leftist trees for fast mergeable priority queues.
- Analyse the time and space complexity of each solution.

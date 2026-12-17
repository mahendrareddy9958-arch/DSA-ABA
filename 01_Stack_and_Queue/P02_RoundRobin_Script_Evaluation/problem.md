# P02 - Round-Robin Answer-Script Evaluation

**Topic:** Stack and Queue Applications (Queue)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
During semester exams a department has a single evaluator but scripts arrive at different times and need different amounts of evaluation time (in minutes). To be fair, the evaluator works on a script for at most one **time quantum** `q`; if the script is not finished it goes to the back of the line. Simulate this using a **circular queue** and print the timeline, and for every script the completion, turnaround (`CT - arrival`) and waiting (`turnaround - burst`) times along with the averages.

## 2. Input Format
Line 1: `n q` (number of scripts, quantum)
Next n lines: `id arrival burst`

## 3. Output Format
Timeline of slices (including idle periods), a table of times per script, and average turnaround / waiting time.

## 4. Algorithm
1. Sort scripts by arrival time (stable insertion sort).
2. `time = 0`. Enqueue all scripts that have arrived (`arrival <= time`).
3. If the queue is empty, jump `time` to the next arrival (evaluator idle).
4. Dequeue a script, run it for `min(q, remaining)`, advance `time`.
5. Enqueue scripts that arrived **during** this slice first, then, if the current script still has work left, enqueue it again (this order is the standard RR convention).
6. Repeat until all scripts finish; compute `TAT = CT - arrival`, `WT = TAT - burst`.

## 5. Explanation of the Program
The queue is a **circular array** (`front`, `rear`, `count`) so that space freed by dequeued elements is reused: `rear = (rear + 1) % MAXN`. Using `count` avoids the classic ambiguity between an empty and a full circular queue. The queue stores only the *index* of a script in the array, so the program never copies structures. The handling of idle time (queue empty but scripts still to arrive) is the tricky part - without it the loop would spin forever.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
4 3
S1 0 5
S2 1 3
S3 2 8
S4 3 2
```
**Output**
```text
Timeline (quantum = 3)
  t=  0..  3  S1
  t=  3..  6  S2
  t=  6..  9  S3
  t=  9.. 11  S4
  t= 11.. 13  S1
  t= 13.. 16  S3
  t= 16.. 18  S3

Script    Arrive  Burst  Completion  Turnaround  Waiting
S1             0      5          13          13        8
S2             1      3           6           5        2
S3             2      8          18          16        8
S4             3      2          11           8        6

Average turnaround time = 10.50
Average waiting time    = 6.00
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | 4 scripts, q = 3, overlapping arrivals | Avg TAT 10.50, Avg WT 6.00 |
| tc2 | Gap in arrivals -> evaluator idle from t=2 to t=10 | idle slice shown |
| tc3 | Invalid quantum (0) | error message |

## 8. Complexity Analysis
- **Time:** O(n^2) for the insertion sort + O(T / min(q,burst)) simulation steps, i.e. O(S) where S is the total number of slices (at most sum of ceil(burst/q)). Each enqueue/dequeue is O(1).
- **Space:** O(n) for the circular queue and script table.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

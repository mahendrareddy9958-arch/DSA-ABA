# P11 - Parking-Permit Table using Linear Probing

**Topic:** Hashing (open addressing)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A campus parking office stores permit numbers in a fixed-size hash table using **open addressing with linear probing**, `h(k) = k mod size`. Support insert, search, delete and print. Deleting a permit must not break the search for permits that were inserted after a collision. Report the slot and the number of probes for each operation and the load factor when printing.

## 2. Input Format
Line 1: `size` (table size)
Line 2: `m` (number of commands)
Next m lines: `I k`, `S k`, `D k` or `P`

## 3. Output Format
One response line per command (the table dump for `P`).

## 4. Algorithm
- **Insert:** probe `h, h+1, h+2, ...` (mod size). Remember the first DELETED slot but keep going until an EMPTY slot is met, to be sure the key is not already stored; then place the key in the remembered slot (or the empty one). If no slot exists the table is full.
- **Search:** probe until the key is found or an EMPTY slot is met (DELETED slots are skipped).
- **Delete:** find the key and mark the slot **DELETED** (tombstone).

## 5. Explanation of the Program
Each slot has a state: EMPTY, OCCUPIED or DELETED. If deleted slots were simply set to EMPTY, a later search would stop early and wrongly report 'not found' for keys that were placed beyond the deleted slot (this is shown in `tc1`: 29 is still found after 22 is deleted). Reusing tombstones for new insertions (36 goes into the slot freed by 22) keeps the table compact. The hash function uses `((k % size) + size) % size` so that negative numbers also map to a valid slot.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
7
13
I 15
I 22
I 8
I 29
S 29
D 22
S 29
I 36
I 15
S 99
P
D 99
I -3
```
**Output**
```text
Permit 15 stored in slot 1 (probes: 1)
Permit 22 stored in slot 2 (probes: 2)
Permit 8 stored in slot 3 (probes: 3)
Permit 29 stored in slot 4 (probes: 4)
Permit 29 found at slot 4 (probes: 4)
Permit 22 deleted from slot 2
Permit 29 found at slot 4 (probes: 4)
Permit 36 stored in slot 2 (probes: 2)
Permit 15 already exists
Permit 99 not found (probes: 5)
  [ 0] -
  [ 1] 15
  [ 2] 36
  [ 3] 8
  [ 4] 29
  [ 5] -
  [ 6] -
  Load factor = 4/7 = 0.57
Permit 99 not found, nothing deleted
Permit -3 stored in slot 5 (probes: 2)
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Collisions, deletion with tombstone, reuse of tombstone, duplicates, negative key | 29 still found after deleting 22 |
| tc2 | Table of size 3 fills up, then delete and re-insert | 'table is full' then success |

## 8. Complexity Analysis
- **Time:** Average O(1) for load factor < 1 (about 1/(1-a) probes); worst case O(size) per operation.
- **Space:** O(size) for the table and the state array.

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

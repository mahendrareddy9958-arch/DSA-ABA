# P12 - Word-Frequency Analyser using Separate Chaining

**Topic:** Hashing (separate chaining)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
Write a program that reads English text until end of input and counts how often each word occurs (ignoring case and punctuation) using a **hash table with separate chaining**. Print the chain length of each bucket, the total and distinct word counts, the load factor, the longest chain and the five most frequent words (ties in alphabetical order).

## 2. Input Format
Any text on standard input (until EOF).

## 3. Output Format
Bucket chain lengths, statistics and a top-5 list.

## 4. Algorithm
1. Read characters; letters build the current word (lower-cased), any other character ends it.
2. `hashWord(w) = (h*31 + c) mod 13` over all characters (polynomial hash).
3. In `addWord`, search the chain of bucket `h`; if the word exists increment its count, otherwise insert a new node at the **head** of the chain.
4. Collect all entries into an array and sort with `qsort` (count descending, then alphabetical).

## 5. Explanation of the Program
Collisions are handled by linked lists, so the table never overflows; the load factor (`distinct / buckets`) can exceed 1. The deliberately small table (13 buckets) makes collisions visible in the 'Bucket chain lengths' line. Polynomial hashing uses all characters, unlike a naive 'sum of letters' hash which maps anagrams to the same bucket. `tc3` shows that `Hello, hello... HELLO!` counts as a single word thrice.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
The quick brown fox jumps over the lazy dog. The dog barks; the fox runs away!
A quick fox is a happy fox.
```
**Output**
```text
Bucket chain lengths: 0 1 1 2 1 1 3 0 0 1 0 2 2
Total words    : 23
Distinct words : 14
Load factor    : 1.08 (distinct/13 buckets)
Longest chain  : 3
Top 5 words:
  1. fox          4
  2. the          4
  3. a            2
  4. dog          2
  5. quick        2
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Two lines of text with repeated words | 23 words, 14 distinct, fox/the = 4 |
| tc2 | Empty input | No words found |
| tc3 | Same word in different cases and punctuation | hello = 3 |

## 8. Complexity Analysis
- **Time:** Average O(1) per word -> O(W) for W words; worst case O(W * chain) if all words collide. Sorting distinct words: O(D log D).
- **Space:** O(D) nodes for D distinct words + O(buckets).

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

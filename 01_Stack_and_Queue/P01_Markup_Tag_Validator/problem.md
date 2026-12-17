# P01 - Mini-Markup Tag Validator

**Topic:** Stack and Queue Applications (Stack)  
**Language:** C (C99)  **Source file:** [`solution.c`](solution.c)

## 1. Problem Statement
A small content-management tool lets authors write pages using simple tags such as `<p>`, `<b>`, `<h1>` and self-closing tags like `<br/>`. Before a page is published, the tool must verify that every opening tag has a matching closing tag and that tags are nested correctly (for example `<b><i>text</b></i>` is wrong). Tag names are case-insensitive and contain only letters and digits.

Write a C program that reads the text from standard input and reports either `VALID` (with the number of tags and the maximum nesting depth) or the first error found.

## 2. Input Format
Arbitrary text (may span several lines) containing tags.

## 3. Output Format
`VALID: <t> tags, maximum nesting depth <d>`, or one of:
- `INVALID: tag #k </x> has no matching opening tag`
- `INVALID: tag #k </x> does not match <y> opened as tag #j`
- `INVALID: <y> (tag #j) is never closed`
- `INVALID: '<' at character c has no closing '>'`

## 4. Algorithm
1. Create an empty stack (stores tag name and serial number).
2. Scan the text; on `<`, find the next `>` and extract the tag name (lower-cased).
3. If the tag ends with `/` (like `<br/>`), ignore it - it needs no partner.
4. If it is an **opening** tag, **PUSH** it and update the maximum stack height.
5. If it is a **closing** tag: if the stack is empty -> error; if the top name differs -> mismatch error; otherwise **POP**.
6. At the end, a non-empty stack means some tag was never closed; otherwise the page is valid.

## 5. Explanation of the Program
**Why a stack?** Tags close in the reverse order in which they were opened (Last-In-First-Out), exactly what a stack provides. The `Stack` struct stores names in a 2-D char array and the serial number of each tag so that error messages can point to the offending tags. `push` returns 0 on overflow instead of crashing. The parser handles `<br/>` by detecting a `/` just before `>`, and rejects empty names (`<>`) or illegal characters. `maxDepth` is simply the highest value of `top + 1` seen, i.e. the deepest nesting.

## 6. Sample Input / Output (`tests/tc1`)
**Input**
```text
<html><body><h1>Title</h1><p>Hello <b>bold <i>both</i></b><br/></p></body></html>
```
**Output**
```text
VALID: 13 tags, maximum nesting depth 5
```

## 7. Test Cases
Each test has an input file `tests/tcN.in` and the expected output `tests/tcN.out`.

| Test | Scenario | Expected highlight |
|------|----------|--------------------|
| tc1 | Well-formed page with nested and self-closing tags | VALID, 13 tags, depth 5 |
| tc2 | Crossed tags `<div><span></div></span>` | mismatch error |
| tc3 | `<b>` never closed before `</p>` | mismatch error |
| tc4 | Text without any tag | VALID, 0 tags |
| tc5 | Closing tag with empty stack (underflow) | no matching opening tag |

## 8. Complexity Analysis
- **Time:** O(L) where L = length of text (each character visited once, each tag pushed/popped once).
- **Space:** O(D) where D = maximum nesting depth (bounded by `MAX_TAGS`).

## 9. How to Compile and Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```

#!/usr/bin/env bash
# Compiles every solution.c and compares its output with tests/*.out
# Usage: ./run_tests.sh            -> run all tests
#        ./run_tests.sh --update   -> regenerate expected outputs (review them!)
cd "$(dirname "$0")" || exit 1
pass=0; fail=0
for src in */*/solution.c; do
  dir=$(dirname "$src"); exe="$dir/solution.out"
  if ! gcc -Wall -Wextra -std=c99 -o "$exe" "$src"; then echo "COMPILE FAIL: $src"; fail=$((fail+1)); continue; fi
  for in in "$dir"/tests/*.in; do
    exp="${in%.in}.out"
    if [ "$1" = "--update" ]; then "$exe" < "$in" > "$exp"; continue; fi
    if "$exe" < "$in" | diff -q - "$exp" >/dev/null; then pass=$((pass+1)); else echo "FAIL: $in"; fail=$((fail+1)); fi
  done
  rm -f "$exe"
done
[ "$1" = "--update" ] && { echo "Expected outputs regenerated."; exit 0; }
echo "Passed: $pass   Failed: $fail"
[ $fail -eq 0 ]

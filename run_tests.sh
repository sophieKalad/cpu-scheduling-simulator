#!/bin/sh

make || exit 1

pass=0
fail=0
actual=$(mktemp) || exit 1
trap 'rm -f "$actual"' EXIT

for input in testcases/*-input.txt; do
    if [ ! -f "$input" ]; then
        echo "No test cases found."
        exit 1
    fi

    expected=${input%-input.txt}-output.txt
    name=$(basename "$input" -input.txt)

    if ./lab6 < "$input" > "$actual" && diff -u "$expected" "$actual"; then
        echo "$name: PASS"
        pass=$((pass + 1))
    else
        echo "$name: FAIL"
        fail=$((fail + 1))
    fi
done

echo "Passed: $pass"
echo "Failed: $fail"

[ "$fail" -eq 0 ]

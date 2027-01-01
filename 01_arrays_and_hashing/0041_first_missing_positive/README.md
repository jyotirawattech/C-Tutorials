# 41 — First Missing Positive

Find the smallest positive integer absent from an array. Duplicates and
values outside the candidate range do not change which values are present.
[LeetCode problem](https://leetcode.com/problems/first-missing-positive/)

This C11 practice adaptation was published on 1 January 2027. Its LeetCode
verdict, runtime, memory, and Beats are **Not captured**. The original Accepted C
submission displays 18 June 2026 at 10:44 with no timezone shown. The original
practice date and assistance are unknown. [Archived notes](../../leetcode/accepted/0041_first_missing_positive/README.md) · [Submission](https://leetcode.com/submissions/detail/2037084114/)

## Track membership without moving values

For an array of length `N`, the answer is in `1..N+1`. At most `N` distinct
members of that range can appear in the input. Reserve one bit for each value
in `1..N`. After scanning the input, bit `v-1` is set exactly when `v`
appeared. Return the first value with a clear bit, or `N+1` if every bit is set.
The final partial byte contributes only its bits within the candidate range.

The caller provides a bitmap of at least `ceil(N / CHAR_BIT)` bytes and
separate result storage. Use disjoint input, scratch and result objects.
The function reads the input as provided. Zero elements returns one. A
false return indicates an invalid argument or insufficient scratch and leaves
scratch and result untouched.

## How much work changes?

Compare with the [archived in-place cyclic placement](../../leetcode/accepted/0041_first_missing_positive/submission.c)
on the same valid input. The archived implementation puts each in-range
value in its home slot before finding the first mismatch. Each successful
swap fills another home slot.

| Dimension | Archived cyclic placement | Packed bitmap |
| --- | --- | --- |
| Worst-case time | Θ(N) | Θ(N), including initialization |
| Extra storage | Θ(1) | `ceil(N / CHAR_BIT)` caller bytes plus Θ(1) local state |
| Input ownership | Permutes input in place | Reads input without moving values |

For `[2,3,4,5,6,7,8,1]`, both return nine. Cyclic placement makes seven
swaps and writes 14 array elements. On a system with eight-bit bytes, the
bitmap initializes one scratch byte and marks eight bits with no writes to
the input. These are counts of the operations in that example. If the array
is already placed, cyclic placement can perform zero swaps. Bitmap scratch
and initialization are the cost of preserving input. A paired benchmark
was **not run**.

## Run the tests

```sh
CC=clang SANITIZERS=undefined make test test-accepted test-comparisons
```

The tests cover the rotated array, signed extrema, repeats, empty input,
a partial final byte, short scratch and comparison against a direct scan
for each candidate value.

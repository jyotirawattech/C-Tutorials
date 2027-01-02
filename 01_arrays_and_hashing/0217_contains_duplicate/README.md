# 217 — Contains Duplicate

Decide whether an array contains the same value at two different positions.
[LeetCode problem](https://leetcode.com/problems/contains-duplicate/)

This C11 practice adaptation was published on 2 January 2027. Its LeetCode
verdict, runtime, memory, and Beats are **Not captured**. The original Accepted
C submission displays 6 March 2021 at 02:18 with no timezone shown. The
original practice date and assistance are unknown. [Archived notes](../../leetcode/accepted/0217_contains_duplicate/README.md) · [Submission](https://leetcode.com/submissions/detail/463988887/)

## Sort a copy and check neighboring values

Copy the input into caller-provided scratch, sort it with `qsort`, then check
neighbors. All occurrences of one value form a contiguous run after sorting,
so a repeated value must produce an equal neighboring pair. The comparator
uses relational comparisons to return a negative value, zero, or a positive
value. This handles the full `int` range.

The input, scratch and result must refer to disjoint storage. Two or more
values require at least one scratch slot per input value. Empty and singleton
inputs return false through the result without using scratch. A false function
return indicates invalid storage, capacity or length and leaves scratch and
the result unchanged.

## How much work changes?

The baseline is the [archived in-place qsort and adjacent scan](../../leetcode/accepted/0217_contains_duplicate/submission.c).
For `N` values, let `Tq(N)` be worst-case sorting time and `Sq(N)` be the
extra memory of the same system's `qsort`. The C interface leaves those
sorting bounds implementation-dependent. Compare on inputs where the baseline
can compare any pair without subtraction overflow.

| Dimension | Archived in-place sort | Checked sort of a copy |
| --- | --- | --- |
| Worst-case time | O(Tq(N) + N) | O(Tq(N) + N), including the copy |
| Extra storage | Sq(N) plus constant state | Sq(N) and N caller-provided ints, plus constant state |
| Input ownership | May reorder the input | Preserves the input |

For `[3, 1, 3]`, both detect a duplicate. The archived solution leaves the
input as `[1, 3, 3]`, so two input positions change. The adaptation copies
three values and changes zero input positions. Positions describe the final
state, and a sort may write a position multiple times. The extra buffer
and copy are the cost of retaining the original order. The archived
comparator also subtracts its operands. A comparison such as
`INT_MAX - INT_MIN` exceeds the signed range. The relational comparator avoids
that overflow. A paired time or memory benchmark was **not run**.

## Run the tests

```sh
CC=clang SANITIZERS=undefined make test test-accepted test-comparisons
```

The harness checks repeated and distinct arrays against an all-pairs oracle
and exercises signed extrema, empty and singleton input, and rejected storage.

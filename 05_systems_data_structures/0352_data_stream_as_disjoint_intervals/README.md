# 352 — Data Stream as Disjoint Intervals

Keep the numbers seen so far as sorted, maximal intervals. A snapshot returns
all intervals in ascending order. [LeetCode problem](https://leetcode.com/problems/data-stream-as-disjoint-intervals/)

This C11 practice adaptation was published on 29 December 2026. Its LeetCode
verdict, runtime, memory, and Beats are **Not captured**. The original Accepted
C submission displays 11 June 2026 at 11:41 with no timezone shown. The original
practice date and assistance are unknown. [Archived notes](../../leetcode/accepted/0352_data_stream_as_disjoint_intervals/README.md) · [Submission](https://leetcode.com/submissions/detail/2029363865/)

## Maintain the intervals as numbers arrive

Binary search locates the neighbors of an incoming value. A value inside an
existing interval needs no change. A value next to a single interval extends it.
A value between two adjacent endpoints joins both intervals and removes the
second entry. Insertion in a gap creates a singleton and moves later intervals
one place to the right. Only neighbors can change because the stored intervals
are already sorted and separated by at least one missing value.

The caller owns the interval storage and the snapshot output. Start with count
zero and supply separate buffers. A duplicate, extension or bridge can work
when storage is full. A singleton that needs an extra slot fails before writing.
Values outside 0 through 10,000 are rejected. A short snapshot buffer leaves the
output and reported count untouched. An empty snapshot needs no output buffer.

## How much work changes?

The [archived disjoint-set index](../../leetcode/accepted/0352_data_stream_as_disjoint_intervals/submission.c)
links adjacent numbers and discovers intervals by scanning its value domain at
snapshot time. Let `V` be the domain size (10,001), `I` the current number of
intervals, and `C` the caller's interval capacity.

| Dimension | Archived disjoint-set index | Sorted interval table |
| --- | --- | --- |
| Add | O(V) worst case for a parent walk | O(1 + log(I + 1)) search, plus O(I) worst-case movement |
| Snapshot | O(V) worst case | Θ(I + 1) including copying the output |
| Persistent state | Θ(V) | Θ(C) caller interval slots |
| Snapshot output | I intervals, with domain-sized pointer and size arrays | I intervals in caller storage |

The archived scan can jump to the end of a discovered run. Each parent walk
stays within its run, so walks from disjoint runs together visit at most the
domain size. On the sparse example `[2, 5000, 9999]` there are no run interiors
to skip. The archived implementation checks all 10,001 domain positions and
returns three intervals. The sorted interval table copies three intervals
straight to the output. These counts describe different source-level operations.

The table moves work to updates. Front insertions and bridges can shift many
intervals, while the archive avoids moving a sorted list. The storage advantage
also depends on caller capacity. A paired runtime or memory benchmark was
**not run**.

## Run the tests

```sh
CC=clang SANITIZERS=undefined make test test-accepted test-comparisons
```

The harness checks snapshots against a direct domain scan, including duplicates,
bridges, endpoint values, empty output, and capacity failures. The archive checks
original source integrity and comparison records separately.

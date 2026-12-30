# 1046 — Last Stone Weight

Repeatedly take the two largest weights. Equal weights disappear, and unequal
weights leave their positive difference. Return the final weight or zero.
[LeetCode problem](https://leetcode.com/problems/last-stone-weight/)

This C11 practice adaptation was published on 30 December 2026. Its LeetCode
verdict, runtime, memory, and Beats are **Not captured**. The original Accepted
C submission displays 15 June 2026 at 12:07 with no timezone shown. The original
practice date and assistance are unknown. [Archived notes](../../leetcode/accepted/1046_last_stone_weight/README.md) · [Submission](https://leetcode.com/submissions/detail/2033567278/)

## Walk down the weight counts

Count each positive weight in a caller-provided array. Process the buckets in
descending order. At the current weight `w`, there is at most one stone from
above the cursor. Keep its weight in `pending`. All other stones are in the
current bucket or a lower one.

If `pending` exists and the current bucket has a stone, those are the next two
largest stones. Keep a remainder at least `w` in `pending`. Send a smaller
positive remainder to its lower bucket. Once there is no pending stone, equal
pairs in the current bucket cancel in one parity check. An odd bucket leaves
one pending stone for the next weight. At the end, only `pending` can remain.

For `W` as the largest input weight, supply `W + 1` scratch counters. The caller
owns separate input, scratch, and result storage. Empty input returns zero.
Invalid arguments, nonpositive weights, and insufficient scratch fail before
writing the scratch or result. The function reads the input without modifying it.

## How much work changes?

Compare with the [archived in-place max-heap](../../leetcode/accepted/1046_last_stone_weight/submission.c)
on the same positive weights. Let `N` be the number of stones and `W` the
largest weight in a nonempty input.

| Dimension | Archived max-heap | Descending weight counts |
| --- | --- | --- |
| Worst-case time | O(N log(N + 1)), including a linear heap build | Θ(N + W), including counting and bucket initialization |
| Extra workspace | O(log(N + 1)) recursive heap repair, plus the input used as the heap | Θ(W + 1) caller counters |
| Input ownership | Mutates the input | Reads the input |

The histogram visits each positive weight index once. Each explicit smash
removes at least one stone, so at most `N - 1` such steps run. With 30 stones all
of weight one, the archived heap makes 30 pop calls across 15 rounds. The
histogram counts those same 30 stones and then cancels all pairs in one bucket.
Both return zero. The counts describe algorithmic operations.

Small weight ranges keep the scratch array and cursor scan cheap. Repeated
weights reduce the number of explicit smashes. A wide sparse range can cost
more memory and work than the heap. A paired
runtime or memory benchmark was **not run**.

## Run the tests

```sh
CC=clang SANITIZERS=undefined make test test-accepted test-comparisons
```

The tests cover repeats, remainders above and below the cursor, nonpositive
weights, empty input, short scratch storage, and comparisons with a direct
largest-two scan. The archive suite separately checks original source integrity
and comparison records.

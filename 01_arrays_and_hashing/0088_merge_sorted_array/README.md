# 88. Merge Sorted Array with an ordered-run fast path

Merge two sorted prefixes into the spare capacity of the first array.
This C practice checks the supplied sizes and can append the second run
directly when the first run already belongs entirely before it.
[LeetCode problem](https://leetcode.com/problems/merge-sorted-array/)

## Approach

Check the counts before adding them or converting the copy length to bytes.
The caller supplies a writable destination and a separate readable source.
The prefixes must already be sorted. A rejected call leaves the destination
unchanged.

If the first run is empty, or its largest value is at most the second
run's smallest value, appending the second run preserves the order.
Otherwise, fill the result from right to left with the larger of the two
remaining end values. The filled suffix is final and there is space for all
unconsumed values. Once the second run is exhausted, the remaining first-run
elements are already in place. On a tie the backward merge writes from the
second run first, placing equal first-run elements earlier.

## Comparison

The [archived backward merge](../../leetcode/accepted/0088_merge_sorted_array/submission.c)
is the baseline. Let `m` and `n` be the input counts, with disjoint sorted
arrays and enough destination capacity. For a common valid input, the
archived counts and their sum must also fit its `int` parameters and
arithmetic.

| Dimension | Archived backward merge | Ordered-run check and backward merge |
| --- | --- | --- |
| Worst-case time | Θ(m + n + 1) | Θ(m + n + 1) |
| Auxiliary space | Θ(1) | Θ(1) |
| Key comparisons when both runs are nonempty and already in merge order | n | 1 |
| Destination elements copied in that case | n | n |

With two ordered runs of 1,024 elements each, the baseline compares the
first run's maximum with every value from the second run. The adaptation
makes one boundary comparison and copies 1,024 elements with `memcpy`.
That removes 1,023 key comparisons on this input. Both versions still do
linear copy work in the second-run length. When the boundary check fails,
the merged scan performs the same key comparisons as the archive, plus
one at the boundary.

This is a source-level comparison count. The amount of data to copy stays
the same on an ordered append, and actual execution depends on the inputs,
the compiler and the library copy routine. Paired benchmark **Not run**.
Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The harness compares all 1,225 pairs
of short sorted runs against concatenation followed by sorting. It checks
destination guards and source preservation, then tests a large ordered
append, integer limits and rejected calls that leave the result untouched.

This is an AI-assisted, locally tested adaptation prepared on 15 December 2026.
LeetCode verdict, runtime and memory for this implementation are **Not captured**.
The [historical Accepted C submission](https://leetcode.com/submissions/detail/2033796939/)
shows June 15, 2026 at 15:40 with timezone unspecified. Original practice date
and assistance are unknown. The archived submission is preserved unchanged.

# 373 — Find K Pairs with Smallest Sums

Return up to `k` index pairs in ascending order of their sums. Each pair takes
one position from each sorted array. [LeetCode problem](https://leetcode.com/problems/find-k-pairs-with-smallest-sums/)

This C11 practice adaptation was published on 27 December 2026. Its LeetCode
verdict, runtime, memory, and Beats are **Not captured**. The original Accepted
C submission displays 15 June 2026 at 12:17 with no timezone shown. The original
practice date and assistance are unknown. [Archived notes](../../leetcode/accepted/0373_find_k_pairs_with_smallest_sums/README.md) · [Submission](https://leetcode.com/submissions/detail/2033580722/)

## Merge the smallest frontiers

Use the shorter array to seed the heap, choosing the left array when lengths
match. Each seeded position starts a sorted stream of sums from the other
array. Store one head from each stream. The heads start in heap order because
the seed array is sorted. Break sum ties by seed index, then by the index in
the other array. Return each pair's indices in original left-right order.

After emitting the root, advance that stream by replacing the root with its
next pair. If its stream is exhausted, move the last heap entry to the root.
One downward repair restores heap order. The heap therefore holds the next
unemitted pair from every retained stream. If only `p` pairs are needed and
there are more than `p` streams, the first `p` stream heads all precede any
omitted head under the tie rule. Later items in an omitted stream cannot rank
higher than its head.

The caller owns the input arrays, the output, and the heap scratch space. Supply
sorted `int32_t` arrays and separate buffers. Sums widen to `int64_t`. The
function checks null pointers and both buffer capacities before writing. It
emits zero pairs for an empty input or zero requested count. The output count
is the smaller of `k` and the number of pairs, computed without an overflowing
product.

## How much does the heap shrink?

The [archived first-array row heap](../../leetcode/accepted/0373_find_k_pairs_with_smallest_sums/submission.c)
seeds from the left array, removes one root per result, and inserts its stream's
next pair when available. The two implementations return the same smallest sums
on their shared input domain. Ties can yield different pairs with the same sum.

Let `m` and `n` be the array lengths, `p = min(k, m × n)` the emitted count,
`B = min(k, m)` the archived heap capacity, and `H = min(p, m, n)` the shorter-array
frontier capacity. These bounds compare nonempty inputs with `k > 0` and sums
that fit the archive's `int` arithmetic.

| Dimension | Archived row heap | Shorter-array frontier |
| --- | --- | --- |
| Worst-case time bound | O(B + p log(B + 1)) | O(H + p log(H + 1)) |
| Heap storage | Θ(B) entries | Θ(H) entries, supplied by the caller |
| Output storage | Θ(p) pairs | Θ(p) index pairs, supplied by the caller |
| Heap repairs per emitted pair | Downward repair and optional upward repair | At most one downward repair |

For arrays of length 10,000 and 2 with `k = 1,000`, the archived version reserves
1,000 heap entries. The shorter-array version needs 2. Both emit 1,000 results.
The heap entry widths differ, so this example compares capacity in entries.
The capacity benefit disappears when the left array is already the shorter one
or both dimensions are at least `k`. A paired runtime or memory benchmark was
**not run**.

## Run the tests

```sh
CC=clang SANITIZERS=undefined make test test-accepted test-comparisons
```

The harness compares against sorted Cartesian products and checks tied sums,
negative values, `int32_t` limits, asymmetric lengths, empty inputs, and short
output or scratch buffers. The archive suite separately checks its original
source files and provenance.

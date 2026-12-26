# 2080 — Range Frequency Queries

Count occurrences of a value between two inclusive indices in a fixed array.
[LeetCode problem](https://leetcode.com/problems/range-frequency-queries/)

This C11 practice adaptation was published on 26 December 2026. LeetCode verdict,
runtime, memory, and Beats for this adaptation are **Not captured**. The original
Accepted C submission displays 11 June 2026 at 16:13 with no timezone shown.
Its practice date and original assistance are unknown. [Archived source and notes](../../leetcode/accepted/2080_range_frequency_queries/README.md) · [Submission](https://leetcode.com/submissions/detail/2029635919/)

## One allocation for the index

1. Count values from 1 through 10,000. Replace each count with the cumulative end
   offset of its value's slice.
2. Walk the input backward. Decrement the corresponding end offset and put the
   input position there. Each write fills the rightmost unfilled slot for that
   value, so the final slice contains ascending positions. The decremented
   offsets become starts. The last sentinel is the input length.
3. For a query, search the value's slice for the first position at least `left`
   and the first at least `right + 1`. Subtract the two slice positions.

`packed_index_create` copies positions into one owned block. The caller can
release the input after construction and frees the index with `free`. The input
length is capped at `INT_MAX`, so a valid `right` is strictly below `INT_MAX`.
Invalid construction arguments and allocation failure return `NULL`. An empty
array can be indexed. Query results are nonnegative for valid intervals, including
zero for an absent value. Invalid intervals, values or a missing index return `-1`.

## How much changes?

The baseline is the [archived separate-list index](../../leetcode/accepted/2080_range_frequency_queries/submission.c).
Let `n` be the input length, `V` the domain bound (10,000), `D` the number of
distinct values in the array, and `f` the occurrences of the queried value.

| Dimension | Archived index | Packed index |
| --- | --- | --- |
| Build time | Θ(n + V) | Θ(n + V) |
| Query time | O(1 + log(f + 1)) | O(1 + log(f + 1)) |
| Retained space | Θ(n + V) | Θ(n + V) |
| Allocation calls on a successful build | D + 3 | 1 |
| Explicit free calls to destroy the index | D + 3 | 1 |

The archive allocates an object, two direct-index tables, and a position list
for each distinct value. The packed version replaces those lists and pointers
with contiguous slices and their offsets. For `[1, 1, 10000, 2]`, the modeled
allocation count drops from six to one. With all 10,000 values present, it drops
from 10,003 to one. The packed index requires one contiguous block and retains a
value-domain table even for sparse input. These counts cover source-level
allocator calls. A paired elapsed-time or memory benchmark was **not run**.

## Run the tests

```sh
CC=clang SANITIZERS=undefined make test test-accepted test-comparisons
```

The harness checks inclusive boundaries, repeated and absent values, empty and
invalid inputs, injected allocation failure, and queries against a direct scan.
The historical archive has its own integrity, object-compilation and comparison
checks.

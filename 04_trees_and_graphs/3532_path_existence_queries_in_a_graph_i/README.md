# 3532. Path Existence Queries in a Graph I

Given values in sorted order, two indices share an edge if their values
differ by at most the threshold. For each pair of indices, determine whether
a path connects them. [LeetCode problem](https://leetcode.com/problems/path-existence-queries-in-a-graph-i/)

## Approach

A gap above the threshold separates two components. All pairs that cross
that gap have at least the same difference because the values are sorted.
Within a stretch with no separating gap, consecutive edges connect every
index in the stretch.

The index stores the positions where new components start, excluding
position zero. A query binary-searches for the first such position strictly
after the smaller endpoint. If that position is at or before the larger
endpoint, the endpoints are disconnected. This search also handles edges
whose difference equals the threshold, ties between values, reversed query
endpoints and self queries.

## API and ownership

Initialize `GapIndex index = {0}`. Call
`gap_index_build(values, length, max_gap, &index)` with a nondecreasing
array of at most `INT_MAX` integers and a nonnegative `uintmax_t` threshold.
An empty array may use a null pointer. Keep the caller's index separate from
the input. The build reads the array and retains only an owned array of
boundary positions. It checks the allocation size, and its comparison
handles the full signed integer range by comparing each side of zero
separately when needed.

A successful build replaces any previous index. A rejected input or
allocation failure preserves it. Keep one owner for each built index to
avoid freeing the same allocation twice. Call
`gap_index_query(&index, first, second, &connected)` to look up each pair
and `gap_index_destroy(&index)` to release the index. An invalid query
leaves the answer unchanged. The same index supports repeated queries
without allocating.

## Comparison

The baseline is the **dense array of component IDs** used by the
[archived implementation](../../leetcode/accepted/3532_path_existence_queries_in_a_graph_i/submission.c).
It stores one integer per position and checks whether two IDs match.
The archived code initializes its first ID unconditionally. The comparison
therefore uses the shared nonempty sorted input domain. The adaptation
also supports empty input. Let `n` be the number of values, `B` the number
of gaps that separate components, and `q` the number of valid queries.

| Dimension | Dense component IDs | Boundary positions |
| --- | --- | --- |
| Preparation | Θ(n + 1) | Θ(n + 1) |
| Gap checks, for n ≥ 1 | n − 1 | n − 1 to count, plus n − 1 to fill if B > 0 |
| Query time | Θ(1) | O(1 + log(B + 1)) |
| Time for q queries | Θ(q) | O(q (1 + log(B + 1))) |
| Retained auxiliary array | n integers | B integers, zero allocations for B = 0 |
| Total auxiliary space | Θ(n + 1) | Θ(B + 1) for one live index |

For 100,000 values in five blocks of 20,000 copies of 0, 2, 4, 6, and 8
respectively, the index has four boundaries at threshold 1.
At four bytes per integer, the dense map requests 400,000 bytes and
the boundaries request 16 bytes for their respective auxiliary arrays.
These counts exclude input, per-query output, fixed index fields and
allocator overhead. During a rebuild, the old boundary array stays live
until the new one is ready. The peak then includes both arrays.

The storage advantage is largest when few gaps separate components. If
almost every gap separates components, array storage is nearly the same
and dense IDs still answer queries in constant time. Paired benchmark
was not run. Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The harness checks 61,050 queries
against direct graph traversal across sorted arrays of length 1 to 6 and
five thresholds. It also checks exact boundary endpoints, read-only input,
full signed ranges, allocation failure, index replacement and the single
allocation of four integer slots in the 100,000-element example.

This is an AI-assisted C practice adaptation prepared on 22 December 2026.
Its LeetCode verdict, runtime and memory are **Not captured**. The historical
[Accepted C submission](https://leetcode.com/submissions/detail/2061378248/)
shows 9 July 2026 at 12:19 with timezone unspecified in the 2 November 2026
capture. The original practice date and assistance are unknown.

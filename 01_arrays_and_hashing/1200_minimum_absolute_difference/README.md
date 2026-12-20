# 1200. Minimum Absolute Difference

Given distinct integers, list the pairs with the smallest absolute difference
in ascending order. [LeetCode problem](https://leetcode.com/problems/minimum-absolute-difference/)

## Approach

Sort the array in place. For distinct values, any pair with an element strictly
between its members has a larger gap than at least one adjacent pair. The first
scan maintains the smallest adjacent gap seen and the count of its occurrences.
The second scan copies exactly those pairs into one allocated array of
`MinimumDifferencePair` structs. Scanning left to right puts the pairs in order.

The practice API also accepts duplicates. It returns one pair per matching
adjacency in the sorted input. Three equal values produce two pairs with that
value, since there are two equal adjacencies.

The comparator uses relational operators so comparison needs no subtraction.
For ordered `int` values, subtraction after conversion to `unsigned int`
gives their mathematical gap by modular arithmetic, provided the unsigned
type represents the full span from `INT_MIN` to `INT_MAX`. A compile-time assertion enforces that requirement.

The caller supplies a writable array of `count` integers and a separate writable
result. Zero elements can use a null pointer. Zero or one element returns an
empty result without allocating. Free the returned `pairs` once with `free`. Retain or free any previously owned pairs before reusing the
result for another successful call.

Invalid arguments, an unrepresentable allocation extent, and allocation failure
preserve the result. A failure detected after sorting can leave the array
sorted.

## Comparison

The baseline is the [archived in-place sort with per-pair allocations](../../leetcode/accepted/1200_minimum_absolute_difference/submission.c).
Both use the same in-place sort and two adjacent scans on the original
distinct-value domain. Let `n` be the input size, `k` the number of returned
pairs, and `T_sort(n)` and `S_sort(n)` the time and auxiliary storage of the
library's `qsort`. Compare successful calls with `n ≥ 2` and gaps representable
by both implementations.

| Dimension | Archived implementation | Contiguous pair array |
| --- | --- | --- |
| Time under unit-cost allocation accounting | T_sort(n) + Θ(n + k + 1) | T_sort(n) + Θ(n + k + 1) |
| Auxiliary space excluding the returned output | S_sort(n) + Θ(1) | S_sort(n) + Θ(1) |
| Returned storage | Θ(k) | Θ(k) |
| Explicit output allocations and corresponding frees | k + 2 | 1 |

The archived code requests a pointer vector, a column-width vector, and one
two-integer block for each pair. The adaptation encodes the two columns in
each struct and requests one array, so the caller can release the full output
with one free. For 1,000 consecutive distinct integers, there are 999 winning
pairs. The archived source makes 1,001 output allocations and the adaptation
makes one. These counts exclude allocations internal to `qsort`. The
contiguous output uses a different API from the archived row-pointer format.

Paired benchmark **Not run**. Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The standalone harness checks 19,531
ordered inputs of length zero through six over five signed keys. The reference
enumerates all distinct-key pairs and uses key frequencies to determine the
zero-gap rows for duplicates. Additional assertions cover `INT_MIN` and
`INT_MAX`, output order, tied minima, invalid arguments, and a forced
allocation failure that preserves the result even though sorting has finished.

This is an AI-assisted local practice adaptation prepared on 20 December
2026. LeetCode verdict, runtime and memory for this implementation are
**Not captured**. The [historical Accepted C submission](https://leetcode.com/submissions/detail/2040527387/)
shows 21 June 2026 at 09:30 with timezone unspecified and 39 of 39 tests.
The original practice date and assistance are unknown.

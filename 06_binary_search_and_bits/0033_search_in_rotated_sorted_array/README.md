# Search in Rotated Sorted Array

Find the original index of a key in a rotated, strictly increasing integer
array. Prepare a view once when several searches will use the same array.
[Problem 33](https://leetcode.com/problems/search-in-rotated-sorted-array/)

This C practice adaptation was prepared on 4 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/0033_search_in_rotated_sorted_array/)
was captured on 2 November 2026. Its submission displayed 21 June 2026
at 10:20, with timezone unspecified. The original practice date and
original assistance are unknown.

## How the checked view works

A valid nonempty array has at most one adjacent drop. With a drop, both
runs must increase strictly, and the last value of the second run must be
smaller than the first value of the first run. That final check rules out
overlapping key ranges, including duplicates across the split.

The view stores the second run's start when there is a rotation. Comparing
the target with the array's first value picks the only run that could
contain the key. Within that run, the lower-bound loop keeps the first
possible matching position in its shrinking interval. The final equality
check distinguishes a hit from an insertion position.

The view borrows caller storage and never writes to the array. The source
array must stay alive and unchanged while the successfully initialized
view is in use. The caller supplies actual input extents and keeps the
array, view and query output separate. Initialization checks the shape,
null pointers and the representable byte size. A rejected initialization
leaves the previous view intact. A missing key leaves the result index
unchanged. An empty view is valid and has no hits.

## Comparison with the archived sorted-half search

Let `n` be the array length and `q` the number of searches on the same
array. On the shared domain of valid, distinct rotated keys and lengths
representable by the archived code, both return the same positions.

| Dimension | Archived sorted-half search | Checked view and lower bound |
| --- | --- | --- |
| Preparation | None. Assumes a valid array. | Θ(n) validation for a valid nonempty array, retaining the pivot. |
| Single lookup | Worst-case Θ(log(n + 1)) for positive n | Worst-case Θ(log(n + 1)) once prepared |
| Total for q lookups | Worst-case Θ(q log(n + 1)) | Worst-case Θ(n + q log(n + 1)) |
| Auxiliary space | Θ(1) | Θ(1), including the view. No array copy. |

For a 1,024-element example, use the even integers 0 through 2,046 rotated
by half and search for the 1,000 distinct keys −1 through −1,000. Count
source-level comparisons between keys, including comparisons between array
elements during preparation. Index and loop checks are outside this model.

- The archived search takes 11 iterations per miss. Each checks equality,
  checks the left half's order and fails the first bound check. That is
  33 key comparisons per miss and 33,000 total.
- View preparation uses 1,025 comparisons. Each miss then uses one run
  choice, ten lower-bound comparisons and one final equality check. That
  is 13,025 total including preparation.

For this workload the view uses fewer key comparisons from 49 misses
onward. A one-off search pays the entire validation pass, and hits near an
early archived midpoint can change the comparison. The model measures
neither elapsed time nor memory consumption.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The standalone harness checks
24,464 queries against linear search across every rotation of test arrays
of length 1 through 32. Separate assertions cover duplicates, invalid
rotation shapes, signed extremes, empty views and unchanged outputs on
miss or rejection.

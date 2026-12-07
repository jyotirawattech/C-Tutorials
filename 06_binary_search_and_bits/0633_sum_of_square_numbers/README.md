# Sum of Square Numbers

Can a nonnegative integer be written as the sum of two integer squares?
[Problem 633](https://leetcode.com/problems/sum-of-square-numbers/)

This C practice adaptation was prepared on 7 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/0633_sum_of_square_numbers/)
was captured on 2 November 2026. Its submission displayed 21 June 2026
at 09:48, with timezone unspecified. The original practice date and
assistance are unknown.

## Keep the squares beside the pointers

Start at zero and the integer square root of the target. At the start
of each iteration, the stored squares equal the squares of their
respective pointers. Every possible answer still to check has both
coordinates between the pointers, inclusive, with the smaller
coordinate first.

If the sum is too small, pairing the left pointer with any smaller
right coordinate still gives too little. Advance the left pointer.
If the sum is too large, pairing the right pointer with any larger
left coordinate still gives too much. Decrease the right pointer.
A match ends the search. Crossing the pointers leaves no pairs.

When a pointer moves, update its square by the difference between
consecutive squares. From `x` to `x + 1`, add `2x + 1`.
From `x` to `x - 1`, subtract `2x - 1`. The right pointer moves
only for a sum above the target, which cannot happen at right zero.

The integer square root starts with `low² ≤ c < high²` for bounds
0 and 65,536. Binary search preserves the inequalities until the
bounds are adjacent. The input can be any `uint32_t`. All square
arithmetic uses `uint64_t`, which holds even the sum of two squares
of 65,535.

## Comparison with the archived direct-squaring scan

Let `c` be the target and `T` the number of pairs visited. For common
nonnegative signed-int inputs on which the baseline's `sqrt` gives
the correct integer bound after truncation, both scans visit the
same pairs in the same order.

| Dimension | Archived direct-squaring scan | Incremental-square scan |
| --- | --- | --- |
| Time | Θ(√c + 1) worst case, with fixed-width square-root setup | Θ(√c + 1) worst case, with 16 integer-root steps |
| Extra space | Θ(1) | Θ(1) |
| Explicitly squaring a variable | 2T in the scan, excluding work inside `sqrt` | 17 during setup, zero in the scan |

At `c = 1,000,003`, the scan starts with a gap of 1,000. This target
is 3 modulo 4, and two squares cannot sum to 3 modulo 4. Each move
narrows the gap by one, so both scans check 1,001 pairs. The archive
computes 2,002 variable squares in the scan. This version computes
17 in total, 16 for the integer root and one to initialize the right
square. That is 1,985 fewer explicit squarings in this model.

The count excludes work inside `sqrt`, multiplication by the constant
two, additions, subtractions, comparisons and loop control. If the
scan checks eight pairs or fewer, the archive has fewer explicit
squarings by this count. The adaptation uses two additional state
variables and a recurrence at each move, and it gives an exact
initial bound over the full unsigned input range.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The harness enumerates sums
of pairs of squares and compares the result at every target from 0
through 10,000. Additional assertions cover signed and unsigned limits,
65,535 squared, that square plus one, and the comparison example.

# 1578. Minimum Time to Make Rope Colorful

Find the minimum removal cost so that neighboring beads have different colors.
Each bead has its own nonnegative removal cost. [LeetCode problem](https://leetcode.com/problems/minimum-time-to-make-rope-colorful/)

## Approach

At most one bead from each original run of one color can survive. For that
run, the cheapest choice is to keep a bead with the largest removal cost.
Keeping one bead from every run is feasible because consecutive runs have
different colors. Together these choices attain the lower bound from all runs.

During the scan, `kept_cost` is the maximum cost in the processed part of the
current run. The total accounts for every other processed bead. Inside a run,
add the smaller of the saved cost and the new bead's cost, retaining the
larger. At a color change, start tracking a new maximum. Each addition is
checked before it happens. A total of exactly `UINT64_MAX` is valid, including
when the sum of all bead costs exceeds that limit.

The API takes two readable arrays of `count` elements and a separate writable
result. Colors are counted bytes, including zero. Empty input returns zero and
can use null input pointers. A missing required pointer, an unrepresentable
cost-array extent, or an overflowing removal total returns false. Any failure
preserves the result. The caller provides actual readable extents and keeps the
result disjoint from the inputs.

## Comparison

The baseline is the [archived adjacent-pair propagation](../../leetcode/accepted/1578_minimum_time_to_make_rope_colorful/submission.c).
For an equal-color pair, it adds the smaller cost and writes the larger to
the second slot for the next comparison. The adaptation carries that value
in a scalar. Compare both on the original problem's valid domain with totals
representable in both versions. Let `n` be the input length and `r` the number
of original color runs.

| Dimension | Archived propagation | Read-only run maximum |
| --- | --- | --- |
| Time | Θ(n + 1) | Θ(n + 1) |
| Auxiliary space | Θ(1) | Θ(1) |
| Source-level writes to input costs | n − r | 0 |

A 1,000-bead single-color run has 999 adjacent pairs with equal color, so the
baseline has 999 input-array assignments and the adaptation has zero. An
alternating rope has no such assignments in either version. The advantage is
preserving caller-owned input, with wider scalar values and an overflow guard.
The write counts describe source assignments. Paired benchmark **Not run**.
Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The standalone harness enumerates
all 66,430 inputs up to length five over three colors and three costs. It
checks each result against all feasible keep subsets and verifies that both
input arrays are preserved. Direct assertions cover empty input, zero removal
cost for an alternating rope with large bead costs, exact `UINT64_MAX`,
overflow with an unchanged result, missing pointers and an overflowing input
extent.

This is an AI-assisted local practice adaptation prepared on 17 December 2026.
LeetCode verdict, runtime and memory for this implementation are **Not captured**.
The [historical Accepted C submission](https://leetcode.com/submissions/detail/462403664/)
shows March 2, 2021 at 09:51 with timezone unspecified and 113 of 113 tests.
Original practice date and assistance are unknown.

# 198. House Robber with checked totals

Choose a subset of house values with no adjacent houses and maximize its sum.
This C practice uses unsigned 64-bit values and reports when the optimum needs
more than 64 bits. [LeetCode problem](https://leetcode.com/problems/house-robber/)

## How it works

Before each house, `one_back` is the best total for the prefix already seen,
and `two_back` is the best for the prefix ending one house earlier. Skipping the
new house keeps `one_back`. Taking it adds its value to `two_back`, leaving the
previous house unselected. Taking the maximum maintains the invariant.

A take sum above `UINT64_MAX` is a feasible total, so the optimum already exceeds
the type's range. Extending the array can still choose that same subset. This
makes early failure exact. The guard checks remaining headroom before adding.
The output is written once after success. The caller owns both the readable
array and a separate writable output. An empty array yields zero, and the
function performs no allocation or input writes.

## Comparison

The fair baseline on common inputs is the [original Accepted rolling `int`
dynamic program](../../leetcode/accepted/0198_house_robber/submission.c). Let
`n` be the number of houses. Common inputs have nonnegative `int` values, a
length representable by `int`, and an optimum at most `INT_MAX`.

| Dimension | Original rolling `int` DP | Checked rolling `uint64_t` DP |
| --- | --- | --- |
| Time on full scans | Θ(n + 1) | Θ(n + 1) |
| Auxiliary space | Θ(1) | Θ(1) |
| Source-level take sums for a valid full scan, n ≥ 2 | n + u | n, plus n overflow guards |
| Largest representable optimum | `INT_MAX` | `UINT64_MAX` |

Here `u` counts steps where take is at least skip. In those steps the original
`MAX` macro evaluates the take expression twice, including ties. With 1,024
houses of value 1, take wins or ties at every step, giving 2,048 source-level take
evaluations versus 1,024 take evaluations and 1,024 guards. A compiler may reuse
the repeated expression. The checked variant can add work on common inputs and
uses wider elements than `int` on platforms with narrower integers.

The benefit is the expanded range and an explicit overflow result. For example,
the exact optimum for `[UINT64_MAX, UINT64_MAX]` is representable because the
houses are adjacent. The optimum for `[UINT64_MAX, 0, 1]` is too large and fails
without overwriting the caller's output. A speed or memory improvement is
unestablished. Paired benchmark **Not run**. Measured speedup and memory
reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The harness checks a normal five-house
input, empty and null arguments, two ways to reach `UINT64_MAX` exactly, and an
overflow that must leave the output intact. A separate subset oracle checks all
9,841 arrays of length zero through eight with values from zero through two.
The bounds above cover the function, excluding the exhaustive test oracle.

This is an AI-assisted, locally tested adaptation prepared on 11 December 2026.
LeetCode verdict, runtime and memory for this implementation are **Not captured**.
The [historical Accepted C submission](https://leetcode.com/submissions/detail/2046775170/)
shows June 26, 2026 at 17:16 with timezone unspecified. Original practice date
and assistance are unknown. The archived submission is preserved unchanged.

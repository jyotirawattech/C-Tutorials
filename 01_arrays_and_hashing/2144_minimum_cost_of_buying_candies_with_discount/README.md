# 2144. Minimum Cost of Buying Candies With Discount

Given prices from 1 through 100, find the lowest total when every two paid
candies can cover one free candy priced at or below both. [LeetCode problem](https://leetcode.com/problems/minimum-cost-of-buying-candies-with-discount/)

## Approach

In descending price order, make every third candy free. If the `r`-th
most expensive free candy costs `x`, those `r` free candies need `2r`
distinct paid candies that also cost at least `x`. Thus `x` can be no higher
than the price at rank `3r`. Taking every third candy attains that bound
for each possible free slot.

The implementation counts prices and sweeps the buckets in descending order.
Before each bucket, `phase` is the number of already processed candies
modulo three. Each full group of three in the current bucket makes exactly
one candy free and leaves the phase unchanged. For a bucket of size `c`,
the remaining `c % 3` candies make `(phase + c % 3) / 3` additional
candies free. The remainder of that sum becomes the next phase.

The caller supplies a readable input prefix and a separate writable result.
The function preserves the input and uses no heap allocation. An empty prefix
costs zero. A null price pointer is valid only with zero capacity. Invalid
counts, out-of-domain prices or an unrepresentable total return failure before
writing the result.

## Comparison

The [archived histogram with a per-candy sweep](../../leetcode/accepted/2144_minimum_cost_of_buying_candies_with_discount/submission.c)
is the baseline. Let `n` be the number of candies, `V` the price range size
(100 here), and `B` the number of occupied price buckets. The comparison
uses valid prices and totals that fit both implementations.

| Dimension | Archived histogram and per-candy sweep | Histogram and bucket arithmetic |
| --- | --- | --- |
| Time | Θ(n + V) | Θ(n + V) |
| Auxiliary storage | Θ(V) integer counters | Θ(V) size counters |
| After counting and apart from scanning V buckets | n per-candy loop bodies | B nonempty bucket bodies |

With 100 candies priced at 100, both versions count all 100 and compute
6,700. The historical sweep handles 100 candies individually. The adaptation
handles one occupied bucket and evaluates the number of paid candies directly.
It uses checked arithmetic and `size_t` counters, which can occupy more space
than the historical `int` counters. When every occupied bucket holds one
candy, `B = n` and the arithmetic offers no reduction in sweep iterations.
The bodies also perform different operations. These counts describe the
source, and the effect on elapsed time is unknown. Paired benchmark **Not run**.
Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The harness compares all 19,531
arrays up to length six over five prices against sorting and skipping every
third item. It also checks a larger equal-price input, empty input, price and
capacity errors, and preservation of result guards and the input. The harness
uses small arrays and leaves near-`SIZE_MAX` total overflow unexercised.

This is an AI-assisted, locally tested adaptation prepared on 16 December 2026.
LeetCode verdict, runtime and memory for this implementation are **Not captured**.
The [historical Accepted C submission](https://leetcode.com/submissions/detail/2046771410/)
shows June 26, 2026 at 17:12 with timezone unspecified. Original practice date
and assistance are unknown. The archived submission is preserved unchanged.

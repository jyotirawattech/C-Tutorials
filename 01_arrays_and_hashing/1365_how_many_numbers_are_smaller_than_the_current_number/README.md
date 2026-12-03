# How Many Numbers Are Smaller Than the Current Number

For each input position, count the values strictly below its value. Equal
values share a count, and the results follow the original input order.
[Problem 1365](https://leetcode.com/problems/how-many-numbers-are-smaller-than-the-current-number/)

This C practice adaptation was prepared on 3 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/1365_how_many_numbers_are_smaller_than_the_current_number/)
was captured on 2 November 2026. Its submission displayed 14 June 2026
at 20:34, with timezone unspecified. The original practice date and
original assistance are unknown.

## How the counts work

Copy each value and its original index into caller-owned scratch. Build a
max heap and repeatedly move its maximum to the end of the remaining heap.
The sorted suffix stays in ascending order, and after the last move the
entire array of pairs is sorted by value.

For a group of equal values starting at index `g` in sorted order, exactly
`g` elements are strictly smaller. Write `g` to the original index of
each member of that group. Sorting pairs can reorder ties because every
pair keeps its original index and ties receive the same result.

The function reads the input and modifies the caller's scratch and output.
All three buffers must be disjoint and valid for the stated extents. An
empty input needs no storage. Missing buffers, insufficient capacity and
unrepresentable array byte sizes fail before a write. There is no internal
allocation.

## Comparison with the archived 101-bin histogram

Let `n` be the number of elements and `R` the number of key values in the
histogram, fixed at 101 in the archived code. Compare on shared inputs in
`[0, 100]` with safe lengths and successful allocation for the baseline.

| Dimension | Archived histogram and prefix counts | Heapsort of value-index pairs |
| --- | --- | --- |
| Time | Θ(n + R), including initialization and prefix conversion | Θ(n log(n + 1)) worst case for positive n. Heap construction and final rank assignment each take Θ(n). |
| Auxiliary space | Θ(R) counters | Θ(n) scratch pairs and Θ(1) other storage |
| Result storage | n allocated `int` values | n caller-owned `size_t` values |
| Key range | `[0, 100]` | Every `int`, including `INT_MIN` and `INT_MAX` |

At `n = 1,024`, the baseline has two 1,024-element passes plus initialization
and prefix conversion over 101 counters. The adaptation builds a heap of
1,024 pairs, then performs 1,023 extractions, each with up to 10 levels of
sifting, followed by the rank pass. Scratch holds 1,024 pairs versus 101
counters. Pairs and counters have different sizes. The sift bound is a work
model, and actual work varies with the values.

The histogram has better worst-case time growth and uses fewer scratch
records at that size. Sorting trades those advantages for support across
the signed integer range without allocating storage proportional to the
numeric span.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The harness checks all 9,841
arrays of length zero through eight over `{INT_MIN, 0, INT_MAX}` against
a direct counting oracle. It also tests duplicates, capacity limits,
null pointers, byte-size guards and untouched storage on rejection.

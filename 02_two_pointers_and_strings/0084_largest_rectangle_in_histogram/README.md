# Largest Rectangle in Histogram

Find the largest rectangle that fits under consecutive unit-width bars.
[Problem 84](https://leetcode.com/problems/largest-rectangle-in-histogram/)

This C practice adaptation uses caller-owned scratch space. The
[historical Accepted C source](../../leetcode/accepted/0084_largest_rectangle_in_histogram/)
was captured on 2 November 2026 and is preserved separately. Its submission
displayed 14 June 2026 at 22:14, with timezone unspecified. The original
practice date and original assistance are unknown. This adaptation was
prepared on 30 November 2026 with AI assistance.

## How the stack works

Each pending entry holds a positive height and the earliest start of its
current span. Heights increase strictly from the bottom to the top. A
shorter bar closes every taller span at the current index. Each pop passes
its start to the next shorter span, which can reach at least that far left.
If that height already has an entry, the existing start is earlier, so the
same entry can cover both bars. A synthetic zero closes any remaining spans
after the last bar. Zero-height bars need no entry.

The input is read-only. The caller supplies valid, disjoint input, scratch
and output storage. An empty input or a histogram of zeros needs no
scratch. The function returns a status for missing pointers, insufficient
scratch or an area above `UINT64_MAX`. Scratch may change on failure. The
output area changes only on success.

## Comparison with the archived index stack

The baseline is the archived C solution's index stack. Compare them on
the same *n* nonnegative heights where the baseline's indexing and area
arithmetic fit in `int` and its allocation succeeds.

| Dimension | Archived index stack | Coalesced height stack |
| --- | --- | --- |
| Time | Θ(n) | Θ(n). Each bar is visited and each entry is pushed and popped at most once. |
| Workspace | Allocates n + 1 indices | Uses caller-provided capacity c. The minimum sufficient c is the peak count of simultaneously pending distinct positive heights, at most n. The function itself uses O(1) other storage. |
| Flat input of 10,000 bars, height 3 | 10,000 active indices before the final zero, and an allocation of 10,001 indices | One active entry in a one-entry workspace. Both compute area 30,000. |
| Strictly increasing positive input | n active indices | n active entries. Each entry also stores a height, so the caller may need more bytes than the original index stack. |

The flat input removes 9,999 of 10,000 simultaneously active stack
records because equal heights share a start. These counts describe stack
occupancy. Bytes depend on record size and caller capacity. Both versions
still read all 10,000 bars. A caller that supplies a smaller buffer gets an
explicit capacity error on inputs needing more space.

Platform runtime, memory, Beats and verdict for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured speedup and memory
reduction are unknown.

## Try it

Run `make test` from the repository root. The standalone harness compares
21,845 small histograms against an interval-minimum oracle, checks the
10,000-bar plateau, and exercises empty, rising, zero-only, insufficient
workspace and 64-bit boundary cases. The plateau test also verifies that
the input is unchanged.

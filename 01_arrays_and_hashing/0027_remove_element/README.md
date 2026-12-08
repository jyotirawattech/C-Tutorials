# Remove Element

Keep every value that differs from the target in the front of the array
and return the length of that prefix. The problem allows the kept values
to change order. [Problem 27](https://leetcode.com/problems/remove-element/)

This C practice adaptation was prepared on 8 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/0027_remove_element/)
was captured on 2 November 2026. Its submission displayed 15 June 2026
at 15:41, with timezone unspecified. The original practice date and
assistance are unknown.

## Fill holes from the right

Keep an accepted prefix `[0, left)` and a half-open interval
`[left, right)` of values still to process. Positions at or beyond
`right` are outside the final prefix. Every retained value from those
positions has already been moved into the prefix.

Advance `left` when its value is already usable. At a target, move
`right` inward past any trailing targets until it finds a usable value
or meets `left`. Copy a usable value into the hole, then advance
`left`. The moved value leaves the unprocessed interval. When the
indices meet, the prefix contains every retained value with its
original multiplicity.

The caller owns the writable span of `count` integers. A zero-length
span may use a null pointer. The result describes only the prefix.
The tail can still contain old values.

## Comparison with archived stable forward compaction

Let `n` be the length, `r` the number of targets, `k = n - r` the
retained length, and `h` the number of original targets within the
first `k` positions. Compare valid spans on the shared input domain
where the length fits in a nonnegative `int`.

| Dimension | Archived stable forward compaction | Unordered hole filling |
| --- | --- | --- |
| Time | Θ(n + 1) | Θ(n + 1) |
| Auxiliary space | Θ(1) | Θ(1) |
| Value-to-target comparisons | n | n |
| Source-level array writes | k | h ≤ min(r, k) |
| Retained order | Preserved | May change |

The archive assigns every retained value to the next output position,
including assignments to the same position. This version leaves values
already usable in the prefix alone. Each original target in that prefix
is filled once, with one retained value from the tail. This saves
`k - h` array writes under the stated model.

In a 1,024-element array with the only target at index zero, the archive
performs 1,023 assignments and the adaptation performs one. If the only
target is at the last index, the adaptation performs zero. When every
position in the retained prefix is originally a target, both perform
`k` writes. This count excludes other source operations and compiler
optimizations. The two scans also have different access patterns. Use
stable compaction if the relative order matters.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The harness checks 39,364
short arrays and targets against retained multiplicity counts, with guards
before and after each span. Separate assertions cover an empty null span
and signed integer extremes.

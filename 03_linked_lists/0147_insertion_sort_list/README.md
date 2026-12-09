# Insertion Sort List

Sort a singly linked list by relinking its nodes.
[Problem 147](https://leetcode.com/problems/insertion-sort-list/)

This C practice adaptation was prepared on 9 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/0147_insertion_sort_list/)
was captured on 2 November 2026. Its submission displayed 21 June 2026
at 09:44, with timezone unspecified. The original practice date and
assistance are unknown.

## Extend the sorted prefix when possible

The list starts with a sorted prefix ending at `tail`. The node after
`tail` is the first unprocessed node. If its key is at least the tail
key, advancing the tail extends the prefix without rewiring a link.

Otherwise, scan the prefix to find the first key strictly greater than
the unprocessed key. The tail is already known to be greater, so the
scan finds that boundary within the prefix. Detach the node from after
the tail and insert it before the greater key. The tail stays at the end
of the sorted prefix. Passing all equal keys during this scan preserves
their original order.

The caller supplies a finite, acyclic list of writable nodes and keeps
ownership. Empty input returns null. The function returns the new head
and changes only links. The temporary sentinel stays on the stack.

## Comparison with archived head-scanning insertion sort

Let `n` be the number of nodes. Both routines sort the same input keys
and reuse the input nodes. The historical code starts each insertion
at the head of the sorted prefix and inserts before equal keys.

| Dimension | Archived head scan | Sorted-tail check |
| --- | --- | --- |
| Worst-case time | Θ(n²) | Θ(n²) |
| Time on strictly increasing input | Θ(n²) | Θ(n) |
| Auxiliary space | Θ(1) | Θ(1) |
| Key comparisons on strictly increasing input | n(n−1)/2 | n−1 |
| Key comparisons on strictly decreasing input | n−1 | 2(n−1) |

The counts are for `n ≥ 2` and exclude pointer tests and rewiring.
In a strictly increasing list of 1,024 nodes, the archived scan makes
523,776 key comparisons. The tail check makes 1,023. Each new key is
already in its final position, so the adaptation skips the prefix scan
and leaves the links in place.

On a strictly decreasing list, each insertion goes at the front, so
the extra tail check costs one comparison per node after the first.
An increasing prefix followed by many copies of a key just below
the largest prefix key still requires long scans. Stability also
requires passing previously inserted equal keys.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The harness checks 9,841
short lists against an independent stable-order oracle that selects
the first unused minimum. It verifies node addresses, unchanged keys
and termination. A 1,024-node already sorted list checks that every
link stays in place.

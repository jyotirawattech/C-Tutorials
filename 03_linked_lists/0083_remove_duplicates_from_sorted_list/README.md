# 83. Remove Duplicates from a Sorted List with caller-owned nodes

Keep the first node of each equal-value run in a sorted singly linked list.
This C practice also returns the remaining nodes as a second list, so the
caller can decide what to do with them.
[LeetCode problem](https://leetcode.com/problems/remove-duplicates-from-sorted-list/)

## Approach

The caller supplies writable nodes in a sorted acyclic chain. Process each
node in its original order. The last kept node identifies the current
run. An equal value appends to the duplicate chain. A different value starts
the next kept run.

After processing a prefix, the kept chain through its tail contains the
first node from each run. The duplicate chain through its tail contains
the other processed nodes in order. Either tail may still point into the unread suffix. Save
the successor before relinking and terminate both chains after the scan.
The result has two disjoint lists with the original node values and identities.
The caller owns all nodes after the operation. The function allocates and
frees no nodes.

## Comparison

The [archived free-on-removal scan](../../leetcode/accepted/0083_remove_duplicates_from_sorted_list/submission.c)
keeps the same nodes on valid sorted acyclic inputs whose duplicates can
be individually freed. Let `n` be the input node count and `d` the number
of duplicates.

| Dimension | Archived free-on-removal scan | Two returned chains |
| --- | --- | --- |
| Scan time | Θ(n + 1), plus d calls to `free` | Θ(n + 1) |
| Value comparisons on nonempty input | n − 1 | n − 1 |
| Auxiliary working space | Θ(1) | Θ(1) |
| Duplicate nodes still owned by caller at return | 0 | d |

For `[-1, -1, -1, 4, 4, 9]`, both scans compare values five times and
keep the first node of each run. The archived version frees three nodes.
The adaptation returns those three nodes in input order. The caller can
reuse them or reclaim them under its own allocation rules. This matters
for nodes stored in an arena or an array, where individual calls to
`free` are invalid.

The second chain preserves node ownership at the cost of keeping the
duplicate nodes live until the caller reclaims their storage. This is an
ownership and operation-count comparison. Paired benchmark **Not run**.
Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The harness checks both lists by
node identity in the six-node example and in all 3,125 combinations of zero
through four nodes for each of five sorted values. It verifies preserved
values, order and termination, including empty and all-equal lists.

This is an AI-assisted, locally tested adaptation prepared on 14 December 2026.
LeetCode verdict, runtime and memory for this implementation are **Not captured**.
The [historical Accepted C submission](https://leetcode.com/submissions/detail/2033723539/)
shows June 15, 2026 at 14:35 with timezone unspecified. Original practice date
and assistance are unknown. The archived submission is preserved unchanged.

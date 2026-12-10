# Implement Queue using Stacks

Build a FIFO with an incoming stack and an outgoing stack.
[Problem 232](https://leetcode.com/problems/implement-queue-using-stacks/)

This C practice adaptation was prepared on 10 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/0232_implement_queue_using_stacks/)
was captured on 2 November 2026. Its submission displayed 14 June 2026
at 22:20, with timezone unspecified. The original practice date and
assistance are unknown.

## Grow the stacks from opposite ends

One array holds both stacks. The incoming stack uses `[0, in_count)`,
with its newest element last. The outgoing stack uses
`[out_start, capacity)`, with its oldest element first. The two ranges
leave a gap between them. If the gap is empty, an enqueue fails.

When the outgoing stack is empty, pop the incoming stack into it.
The reversal puts the oldest value at the front. At each move, both
bounds decrease by one, so the write stays outside the remaining
incoming stack. When the array starts full, the source and destination
of each move are the same slot, which preserves the value.

The caller initializes the queue with `queue_init` and a writable buffer
with room for `capacity` integers, then keeps the buffer alive while
the queue uses it. The queue stores a pointer and borrows the buffer.
The queue object, its buffer and any output integer must be disjoint.
A zero-capacity buffer may be null. Peek can move items between stacks.
A failed enqueue, peek or dequeue leaves the queue as it was, and a
failed read leaves its output untouched.

## Comparison with the archived two-array queue

Let `C` be the maximum number of items allowed in the queue and
`m` the number of items a peek or dequeue transfers. Compare valid
FIFO traces with at most 100 live items. The historical implementation
reserves two inline arrays of 100 integers each.

| Dimension | Archived two-array queue | Shared-buffer queue |
| --- | --- | --- |
| Reserved element slots at logical capacity 100 | 200 | 100 |
| Enqueue | Θ(1) | Θ(1) |
| Peek or dequeue | Θ(m + 1) | Θ(m + 1) |
| Amortized operation cost | Θ(1) | Θ(1) |
| Payload storage model with two C-slot arrays versus one | Θ(C) | Θ(C) |

Each item is pushed onto the incoming stack and transferred at most
once before it leaves. Both versions can still move up to `C` items in
a single peek or dequeue. Sharing the unused space between stacks saves
100 reserved integer slots at capacity 100. The count excludes metadata
and allocator costs and does not measure memory use on a running system.

The archived partitioning can hold more than 100 items on some traces
if neither stack exceeds 100. The comparison uses the same 100-item
limit. The adaptation makes that total limit explicit and checks full
and empty operations. It requires the caller to provide storage of the
chosen size.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The harness checks 32,805
eight-operation sequences at capacities zero through four against a
shift-based FIFO oracle. It checks exact values, empty and full
behavior, stack bounds and guard words around the buffer. Separate
assertions cover null arguments and an unchanged output on failure.

# 1441. Build an Array With Stack Operations one operation at a time

Read the integers from 1 through a limit in order. Push each value you read.
Pop it immediately if it does not belong in the target. Stop when the last
target value has been kept. [LeetCode problem](https://leetcode.com/problems/build-an-array-with-stack-operations/)

## Approach

The caller initializes the iterator with a strictly increasing target in
`[1, limit]`, then requests one operation at a time. The iterator borrows that
array. Its state records the last value read, how many target values have
been kept, and whether the most recent push needs a matching pop.

With no pop pending, the emitted prefix leaves exactly the first `kept`
target values on a consumer's stack. A pending pop means one extra value is
on top and must come off before the next push. Each push either advances the
target prefix or schedules that pop. This invariant also makes the next
unread target strictly greater than the previous stream value, so the final
push can reach `UINT32_MAX` without a subsequent increment.

The caller keeps the target readable and unchanged throughout iteration and
provides a separate operation slot. Invalid initialization leaves the existing
iterator intact. An empty target yields no operations. A pull with a null
argument or an exhausted iterator returns false and preserves the output slot.

## Comparison

The [archived materializing evaluator](../../leetcode/accepted/1441_build_an_array_with_stack_operations/submission.c)
allocates one pointer array and fills it with references to two string
literals. For common valid nonempty inputs, let `k` be target length, `h` its
last value, `q = 2h - k` the full operation count, and `r ≤ q` the number of
operations the consumer wants. Assume the archived arithmetic and allocation
are valid for these inputs.

| Dimension | Archived pointer array | Pull iterator |
| --- | --- | --- |
| Time to produce all operations | Θ(h) | Θ(k + q), equivalent to Θ(h) |
| Time to initialize and produce the first r operations | Θ(h) | Θ(k + r) for a nonempty target |
| Auxiliary state, excluding input and retained output | Θ(1) | Θ(1) |
| Output retained by the producer | 2h pointer slots reserved for q results | Zero output slots, with one result slot supplied per pull |

For `[4, 1000]`, there are 1,000 pushes and 998 pops. The archived version
reserves 2,000 pointer slots even if the caller wants only the first two
operations. The iterator validates two target elements and can return those
two operations without generating the other 1,996. It keeps fixed state
when a consumer processes and discards each operation.

A consumer that needs the complete retained list still needs Θ(q) output
storage. The comparison counts producer slots and modeled work. Actual byte
usage depends on the consumer's storage choices, element types and platform.
The validation pass and per-pull call have costs on full consumption.
Paired benchmark **Not run**. Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The harness replays all 256 subsets
of values 1 through 8, verifying final stack contents and operation counts.
It also checks invalid targets, null arguments, empty and exhausted streams,
a paused sparse stream, and a state at the final representable integer.

This is an AI-assisted, locally tested adaptation prepared on 13 December 2026.
LeetCode verdict, runtime and memory for this implementation are **Not captured**.
The [historical Accepted C submission](https://leetcode.com/submissions/detail/2032945463/)
shows June 14, 2026 at 20:43 with timezone unspecified. Original practice date
and assistance are unknown. The archived submission is preserved unchanged.

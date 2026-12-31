# 994 — Rotting Oranges

Each minute, a rotten cell can rot an adjacent fresh cell. Find when the last
fresh cell rots, or report that some fresh cells never rot. Empty cells block
the spread, and adjacency uses the four cardinal directions.
[LeetCode problem](https://leetcode.com/problems/rotting-oranges/)

This C11 practice adaptation was published on 31 December 2026. Its LeetCode
verdict, runtime, memory, and Beats are **Not captured**. The original Accepted
C submission displays 26 June 2026 at 17:19 with no timezone shown. The original
practice date and assistance are unknown. [Archived notes](../../leetcode/accepted/0994_rotting_oranges/README.md) · [Submission](https://leetcode.com/submissions/detail/2046777765/)

## Keep time at the frontier

Start with all initially rotten cells in the queue. At the start of each
minute, save the queue's current end. Process only the entries before that end.
Mark fresh neighbors in scratch as soon as they enter the queue. That admits
each cell once and prevents a newly rotten cell from spreading until the next
minute. The original grid stays readable throughout.

Use a flat row-major grid of bytes with values 0 for empty, 1 for fresh and 2
for rotten. For a nonempty grid, supply separate queue and state buffers with
at least one entry per cell, and separate result storage. The function checks
dimensions, capacity and cell values before changing any output or scratch.
A zero dimension or a grid without fresh cells yields zero minutes.
`SIZE_MAX` in the result means some fresh cells are unreachable. A false
return means an invalid input.

## How much work changes?

The baseline is the [archived multi-source BFS](../../leetcode/accepted/0994_rotting_oranges/submission.c).
It stores row, column and minute in each entry of a fixed 100-record queue.
On the shared domain of valid nonempty grids up to 10 by 10, let `R` and `C`
be the row and column counts and `N = R × C`.

| Dimension | Archived BFS | Frontier BFS |
| --- | --- | --- |
| Worst-case time | Θ(N) | Θ(N) |
| Auxiliary storage | Θ(1) on the bounded domain, with 100 `Node` records | Θ(N), with `N` queue indices and `N` state bytes |
| Input ownership | Marks the input grid | Marks caller scratch |
| Queue payload | Row, column and minute | Flat cell index |

In a ten-cell row with the leftmost cell rotten and the other nine fresh, both
return nine minutes and enqueue ten cells. The baseline stores ten per-entry
minute values. The adaptation stores none and advances one shared minute
counter per frontier. That reduces the fields written per enqueue. The
adaptation computes a column from each dequeued index and uses state
scratch to preserve the grid. The baseline declares a fixed 100-record
queue. The adaptation scales scratch with the actual grid and supports
larger rectangles when the caller supplies enough storage. A paired time
or memory benchmark was **not run**.

## Run the tests

```sh
CC=clang SANITIZERS=undefined make test test-accepted test-comparisons
```

The harness compares the result to synchronous minute-by-minute simulation
and covers multiple start cells, isolated fresh cells, a grid beyond 100
cells, empty dimensions, invalid cells, capacity errors and input preservation.

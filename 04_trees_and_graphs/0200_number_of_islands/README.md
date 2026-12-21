# 200. Number of Islands

Count groups of land cells connected through shared edges in a rectangular
grid. [LeetCode problem](https://leetcode.com/problems/number-of-islands/)

## Approach

Scan the grid by row. A column's label refers to the cell above until the scan
reaches that column, then to the current cell. Each land cell starts as a
new component. Join its label to land above and to its left, and decrement
the count only if a join combines two distinct components. At each step the
count represents the components in the grid prefix already scanned.

After a row, resolve its labels to their roots and renumber those roots densely.
The next row can reach earlier cells only through this row. Components absent
from this row still contribute to the count, and their labels can be discarded.
At most one row of preceding labels and one row of newly created labels can
coexist. Water uses the reserved label 0.

The input is a read-only array of `rows * cols` bytes in row-major order,
with one `'0'` or `'1'` byte per cell. The caller supplies a separate writable
result. An empty dimension returns zero without allocating and permits a null
input. Invalid arguments, unsupported dimensions, invalid cells, and
allocation failure leave the result unchanged. The function frees its workspace
before returning.

## Comparison

The fair baseline is **read-only breadth-first flood fill with a visited
array and a queue**. It allocates one visited byte and capacity for one
`size_t` queue index per cell. Let `r` be the row count, `c` be the column
count, and `n = r * c` for a nonempty grid. Both count orthogonally connected
components and leave the grid unchanged.

| Dimension | Read-only breadth-first flood fill | Row labels with union-find |
| --- | --- | --- |
| Time, excluding allocator internals | Θ(n) | O(n log(c + 1)) worst-case upper bound |
| Auxiliary space | Θ(n) | Θ(c) |
| Requested auxiliary array payload | n bytes + n × sizeof(size_t) | (7c + 3) × sizeof(size_t) |

The row-based approach allocates `c` column labels and three arrays of
`2c + 1` entries for parents, component sizes and label compaction. The
union-by-size rule bounds tree height logarithmically in row width. The scan
does a constant number of union and root operations per cell, with path
compression and a compaction pass per row.

For 10,000 rows and 32 columns with an eight-byte `size_t`, these layouts
request 2,880,000 bytes and 1,816 bytes respectively, a difference of 2,878,184
bytes. The figures exclude input, caller result and allocator overhead. The
advantage is largest for tall, narrow grids. Breadth-first flood fill has a
tighter worst-case time bound, and on a single row its array payload can be
smaller. No paired benchmark was run. Measured speedup and memory reduction
are unknown.

The [archived recursive flood fill](../../leetcode/accepted/0200_number_of_islands/submission.c)
has Θ(n) time and can use Θ(n) call frames in the worst case. It marks cells
by changing the grid, while the two read-only approaches above preserve it.

## Checks and provenance

Run `make test` from the repository root. The harness checks all 9,418 binary
grids over the included shapes of up to four rows and four columns and at most
12 cells. A separate breadth-first oracle verifies the counts, and every cell
is checked for preservation. Additional cases cover a row that joins two
previous components, a cycle, 5,000-row label reuse, empty dimensions, invalid
inputs, and allocation failure.

This is an AI-assisted local practice adaptation prepared on 21 December 2026.
Its LeetCode verdict, runtime and memory are **Not captured**. The historical
[Accepted C submission](https://leetcode.com/submissions/detail/2046776629/)
shows 26 June 2026 at 17:18 with timezone unspecified in the 2 November 2026
capture. The original practice date and assistance are unknown.

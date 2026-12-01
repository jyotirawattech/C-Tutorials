# Subrectangle Queries

Apply a value to every cell in an inclusive rectangle, then read individual
cells. This implementation writes changes directly to a row-major matrix.
[Problem 1476](https://leetcode.com/problems/subrectangle-queries/)

This C practice adaptation was prepared on 1 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/1476_subrectangle_queries/)
was captured on 2 November 2026. Its submission displayed 11 June 2026
at 16:22, with timezone unspecified. The original practice date and original
assistance are unknown.

## How it works

Every cell holds the value from the most recent successful update covering
that cell, or its initial value if no update covered it. A write validates
the entire inclusive range before updating its rows. A read validates the
coordinates and returns the value at `row * cols + col`.

The caller keeps ownership of a live, writable array of at least
`rows * cols` integers. A read uses separate output storage. The functions
check for a null pointer, zero dimensions, a shape whose byte size cannot
fit in `size_t`, and out-of-range coordinates. The caller supplies the actual
allocation extent. Rejected updates leave the matrix unchanged, and
rejected reads leave the output unchanged.

## Comparison with the archived reverse update log

Let `R` and `C` be the dimensions, `A` the area of a requested update and
`U` the number of updates already recorded. Compare valid operations with
the same initial grid. The archived baseline assumes successful allocation
and room in its reserved 500-record log.

| Dimension | Archived reverse update log | Eager updates |
| --- | --- | --- |
| Update | Θ(1) to append one rectangle | Θ(A) to write the covered cells |
| Point read | Worst-case Θ(U + 1), with an early return for a recent match | Θ(1) direct access |
| Storage | Both need Θ(RC) for the grid. The baseline reserves 500 additional update records. | Θ(1) auxiliary space and no retained history. The caller's grid is mutated. |

For a 32 × 32 grid, apply 128 updates to rows 0–3 and columns 0–3, then
read cell (31, 31) 200 times. The log baseline appends 128 records and examines
25,600 rectangles before its 200 fallback cell reads. The eager version
does 2,048 cell stores and 200 direct reads. These are counts from the two
algorithms. Rectangle examinations and cell stores have different costs.

A workload with large updates and few reads can favor the log because each
update appends a single record. Eager updates favor repeated reads that would
scan much of the log, and require permission to modify the supplied matrix.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The standalone harness checks
overlap and last-write behavior, untouched cells, invalid dimensions and
ranges, and unchanged output after a rejected read. It verifies all 12 cells
after each of 600 updates against a chronological replay, for 7,200
differential checks.

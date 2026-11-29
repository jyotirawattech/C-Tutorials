# Reverse Pairs

Count pairs of indices `i < j` where the value at `i` exceeds twice the value
at `j`. The array `[1, 3, 2, 3, 1]` has two such pairs.

This is AI-assisted C11 practice for [LeetCode 493](https://leetcode.com/problems/reverse-pairs/),
dated 29 November 2026. The [archive](../../leetcode/accepted/0493_reverse_pairs/)
preserves the [original Accepted C submission](https://leetcode.com/submissions/detail/2041566308/)
and its displayed submission date. Original practice date and assistance are
unknown. Judge verdict, runtime, memory and Beats for this adaptation are
**Not captured**.

## Count before merging

Start with single-element sorted runs. At each pass, adjacent runs come
from disjoint ranges of the original array. Every left-run index originally
preceded every right-run index. For a value in the left run, the right-run
values whose double is smaller form a prefix. As the left value increases,
the end of that prefix can only move forward. Count those cross-run pairs
and merge the two runs. Each pair is counted at the pass where its two
indices first belong to the same merged run.

Write each merged run into the other scratch array. The two scratch arrays
swap roles for the next pass, so that pass can read the sorted runs directly.
The function checks whether doubling the right value would exceed the range
of `int` before multiplying it.

## Call it with scratch space

`countReversePairs(values, count, first, second, capacity, &result)` reads
the input and writes the count to separate output storage. For `count` of
two or more, supply two writable scratch arrays of the stated capacity,
each at least `count` ints. All used regions must be disjoint and have valid
storage for their declared extents. The function checks lengths, pointer
presence and representable extents. Invalid arguments return false before
writing. Zero elements can use a NULL input, and zero or one element needs
no scratch. The counted-pair bound for `count <= UINT32_MAX` fits a `uint64_t`.
The input and unused scratch are unchanged.

## How much better, and why?

The baseline is the archived **recursive merge and copy-back** C source.
Compare the two for the pair count on shared valid inputs where that
implementation's count fits its `int` result. Let `n` be the array length.

| Dimension | Archived merge and copy-back | Alternating scratch arrays |
| --- | --- | --- |
| Time for n ≥ 2 | Θ(n log n) | Θ(n log n) |
| Auxiliary storage | n temporary ints plus O(log n) call depth | 2n caller-provided ints plus O(1) other space |
| Post-call input | Sorted in place | Original order preserved |
| Array stores for n a power of two, n ≥ 2 | 2n log₂(n) | n + n log₂(n) |

For each merge level the archive writes the full level to temporary
storage and copies it back. The adaptation copies the input once and
writes each merge level once. For `n = 16`, this is **128 versus 80
array-element stores**. The trade-off is a second scratch array of 16 ints
in that example. The wider counter and untouched input are additional
contract differences. These source-level store counts exclude scalar
assignments and allocation internals. Paired benchmark **Not run**.
Measured elapsed-time and process-memory gains are unknown.

## Tests

Run `make test` from the repository root. The harness compares all arrays
through length eight over `{INT_MIN, -1, INT_MAX}` with a quadratic oracle.
It checks mismatched run lengths, unchanged input, unused scratch and
invalid calls. For 65,537 copies of −1, every index pair qualifies and
the checked result is 2,147,516,416.

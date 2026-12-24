# 686. Repeated String Match

Find how many copies of a byte sequence are needed to contain a pattern as a
contiguous match. [LeetCode problem](https://leetcode.com/problems/repeated-string-match/)

## Approach

A match in the repeated sequence can shift left by whole copies until its start
is within the first copy. Its last byte lies within the first `n + m - 1`
bytes, where `n` is the base length and `m` is the pattern length. Scan
that far at most, wrapping the base cursor at the end of each copy.

The Knuth–Morris–Pratt (KMP) prefix table records the longest proper prefix
that is also a suffix for each pattern prefix. During the scan, the matched
length tracks the longest pattern prefix ending at the last byte consumed.
On a mismatch, the table gives the next possible length without rereading
the text. The first full match ends earliest. Divide the number of bytes
consumed by the base length and round up to get the minimum copy count.

`minimum_repetitions` receives read-only arrays with explicit lengths, so
zero bytes are ordinary input. A null array needs length zero. An empty
pattern matches with zero copies. An empty base cannot match a nonempty
pattern. The function checks the scan bound and allocation size, frees its
prefix table, and leaves the output slot unchanged on no match, invalid
input or allocation failure.

## Comparison

The baseline is **materialized repeats with up to two `strstr` searches**, as
in the [archived C submission](../../leetcode/accepted/0686_repeated_string_match/submission.c).
Compare both on valid nonempty NUL-terminated strings within the original
integer bounds. Define `k = ceil(m/n)` and let `S(t,m)` denote the search
work for text length `t` and pattern length `m` in the chosen C library.

| Dimension | Materialized repeats | Virtual-repeat KMP |
| --- | --- | --- |
| Preparation and scan | Θ(n + m) length and copy work, plus S(kn,m) and, if the first search fails, S((k+1)n,m) | O(n + m) worst-case work with supplied lengths, including the prefix table |
| Requested auxiliary payload | (k+1)n + 1 bytes for one repeated buffer | m × sizeof(size_t) bytes for one prefix table |
| Work before early success | Construct the first k copies and search | Fill the table and consume bytes through the first match |

The C interface does not specify a portable asymptotic bound for `strstr`.
The virtual scan avoids copying repeated text and supplies its own linear
bound. It can use more workspace on inputs with a long pattern and a short
base because each table entry stores a length.

| n | m | Materialized buffer | KMP table with 8-byte size_t |
| ---: | ---: | ---: | ---: |
| 4,096 | 4 | 8,193 bytes | 32 bytes |
| 2 | 4,096 | 4,099 bytes | 32,768 bytes |

These are requested payload sizes calculated from the two implementations.
They exclude input, the output count, allocator overhead and any library
search workspace. No paired timing or peak-memory benchmark was run.

## Checks and provenance

Run `make test` from the repository root. The harness compares 3,937 short
input pairs with direct matching, including embedded zero and high bytes.
It also checks a boundary-crossing match, prefix fallback, invalid lengths,
empty inputs and unchanged output after allocation failure.

This is an AI-assisted local C practice adaptation prepared on 24 December
2026. Its LeetCode verdict, runtime and memory are **Not captured**. The
historical [Accepted C submission](https://leetcode.com/submissions/detail/2033715692/)
shows 15 June 2026 at 14:28 with timezone unspecified in the
2 November 2026 capture. The original practice date and assistance are
unknown.

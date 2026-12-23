# 22. Generate Parentheses

Generate each balanced string formed from `n` pairs of parentheses. [LeetCode problem](https://leetcode.com/problems/generate-parentheses/)

## Approach

Visit a prefix only while the counts satisfy `0 ≤ closed ≤ opened ≤ n`.
Append `(` if an opening parenthesis remains. Append `)` only when there is
an unmatched opening parenthesis. Every balanced string follows exactly one
path through these choices, and opening first gives lexicographic order.

`visit_parentheses` accepts 0 through 8 pairs and a non-null callback. The
callback receives each NUL-terminated word in one reusable 17-byte buffer.
Its `const char *` is borrowed for the duration of the callback. Copy the word
inside the callback if the consumer needs to retain it. With zero pairs, the
function delivers the empty word once.

Return `true` from the callback to continue or `false` when you have enough.
A `false` return stops the traversal immediately and yields
`PARENTHESIS_VISIT_STOPPED`, even if the delivered word was the last one.
Traversal to completion yields `PARENTHESIS_VISIT_COMPLETE`. Invalid arguments
yield `PARENTHESIS_VISIT_INVALID` without calling the callback.

## Comparison

The baseline is **collecting depth-first backtracking**, as in the
[archived C submission](../../leetcode/accepted/0022_generate_parentheses/submission.c).
On the shared domain from 1 to 8 pairs, compare a consumer visiting the
collection in order with the same consumer receiving each word directly.
Let `C_n` be the number of balanced words and `W = 2n + 1` their byte length
including the terminator. The bounds exclude the consumer's own work and
allocations.

| Dimension | Collected backtracking | Callback traversal |
| --- | --- | --- |
| Work to enumerate everything | Θ(C_n W), including the full-word copies | O(C_n W) upper bound, with no intermediate copies |
| Work to deliver `k` words when the consumer stops | All `C_n` words are copied before the consumer starts | At most `1 + 2nk` prefix visits through the `k`th callback |
| Traversal workspace | O(n) call frames and a `W`-byte heap buffer | O(n) call frames and a fixed 17-byte automatic buffer |
| Generator-owned result storage | 1,500 pointer slots and `C_n` separately allocated `W`-byte words | Zero retained result bytes |
| Generator allocation requests on successful full enumeration | `C_n + 2` | Zero |

Every visited prefix before an early stop belongs to at least one delivered
word, so the visit count is bounded by the total length of those paths.
For eight pairs, the collector produces 1,430 words. With 8-byte pointers,
its retained result requests 12,000 bytes for pointer slots and 24,310 bytes
for words, totaling 36,310 bytes. The separate 17-byte workspace, call frames
and allocator overhead are excluded from that payload. The visitor requests
no heap memory itself. Stopping after the first word at this size reaches
17 prefixes and delivers one callback.

The visitor favors consumers that count, scan or stop early. A consumer
that needs all words later must copy them and bears that storage cost.
The allocation and prefix counts are derived from the two implementations.
Paired timing and peak-memory benchmarks were not run.

## Checks and provenance

Run `make test` from the repository root. The C harness checks all 2,056 words
from zero through eight pairs in exact order against an independent bit-pattern
oracle. It also checks callback termination, invalid arguments and buffer reuse.

This is an AI-assisted C practice adaptation prepared on 23 December 2026.
Its LeetCode verdict, runtime and memory are **Not captured**. The historical
[Accepted C submission](https://leetcode.com/submissions/detail/2046778526/)
shows 26 June 2026 at 17:20 with timezone unspecified in the 2 November 2026
capture. The original practice date and assistance are unknown.

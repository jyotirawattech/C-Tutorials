# Merge Strings Alternately

Take one byte from each input in turn, starting with the left input. Append
the remaining bytes when either input runs out.
[Problem 1768](https://leetcode.com/problems/merge-strings-alternately/)

This C practice adaptation was prepared on 2 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/1768_merge_strings_alternately/)
was captured on 2 November 2026. Its submission displayed 22 June 2026
at 13:30, with timezone unspecified. The original practice date and original
assistance are unknown.

## How the merge works

After `i` paired iterations, the destination contains two bytes for each
position through `i - 1`, in left-right order. At most one input has a tail
after the paired loop. The function copies that tail and appends a zero byte.

The caller supplies the input lengths and a separate writable destination
with room for all bytes and the final zero. The input spans may share storage.
Either input may be null when its length is zero. The function rejects missing
required pointers, an overflowing total and insufficient capacity before
writing anything. The caller keeps ownership of every buffer and supplies
valid extents. This is a byte merge. Callers using embedded zero bytes read
the result by length.

## Comparison with the archived two-scan merge

Compare the same NUL-terminated inputs of lengths `m` and `n`, with lengths
and output size in the archived code's `int` range and successful allocation.
The baseline calls `strlen` twice, allocates the result, and then weaves the
inputs. This version takes lengths from the caller and writes into storage
that can be reused.

| Dimension | Archived `strlen` and heap allocation | Explicit lengths and caller storage |
| --- | --- | --- |
| Time | Θ(m + n + 1) | Θ(m + n + 1) |
| Storage | Θ(m + n + 1) result allocated by the function, Θ(1) other working space | Same result size in caller storage, Θ(1) other working space |
| Logical source-byte work | `m + n + 2` positions for length discovery, including input terminators, then `m + n` payload bytes to copy | `m + n` payload bytes to copy when lengths are already known |

For lengths 4,096 and 1,024, this avoids a separate scan of 5,122 logical
positions. Both implementations copy 5,120 payload bytes and write 5,121
output bytes including the terminator. This model describes source-level
work. It does not count machine loads or time the library's `strlen`.

If the caller only has C strings, length discovery still needs to happen.
The caller also provides enough non-overlapping output storage. Those
responsibilities buy a merge with no internal allocation and a capacity check
before any writes.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The harness checks all 14,641
pairs of spans up to four bytes over a three-byte alphabet that includes
zero. It also tests empty and overlapping input spans, short output,
missing pointers and totals that cannot include a terminator. Guard bytes
check that rejected calls preserve the destination.

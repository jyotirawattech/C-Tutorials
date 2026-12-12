# 150. Reverse Polish Notation with checked operands

Evaluate a postfix expression made of decimal integers and the four arithmetic
operators. This C practice evaluates exact signed 32-bit results and reports
invalid expressions or insufficient scratch space.
[LeetCode problem](https://leetcode.com/problems/evaluate-reverse-polish-notation/)

## Approach

After each token, the stack contains the values of completed subexpressions
whose parent operator has yet to be read. A number pushes one value. An operator
needs the last two values, in left-then-right order, and replaces them with one
value. An expression is complete when the final depth is one.

A decimal token allows one optional sign and at least one digit. The parser
checks the range after every digit. The digit step starts from a magnitude of
at most 2³¹, so multiplying by ten and adding one digit fits in `int64_t`. The
arithmetic step widens both operands to `int64_t`, which also fits every product
of two `int32_t` values. Division follows C truncation toward zero. The result
of each operation must fit in `int32_t`, and a zero divisor fails.

The caller owns the token strings, a disjoint writable stack and a separate
result slot. The function neither allocates nor modifies token strings. A
failed call leaves the result slot untouched. Scratch contents may change.
The caller must supply a real array of the stated capacity.

## Comparison

The [archived array-stack evaluator](../../leetcode/accepted/0150_evaluate_reverse_polish_notation/submission.c)
is the baseline. Both solve the same task on valid expressions when the
baseline allocation succeeds, token count fits in `int`, and operands and
intermediate values fit in both `int` and `int32_t`. Let `t` be token count, `L`
the total number of decimal token characters, `p` peak stack depth, and
`c` the caller's scratch capacity.

| Dimension | Archived array stack | Checked caller-owned stack |
| --- | --- | --- |
| Time on valid input | Θ(t + L) with linear decimal conversion | Θ(t + L) |
| Operand storage | Θ(t) slots allocated for all tokens | Θ(c) caller slots, valid with c ≥ p |
| Extra working storage outside stack | Θ(1) | Θ(1) |
| Operand slots with a 1,000-term left fold | 1,999 reserved | 2 supplied |

The left fold `1 1 + 1 + …` alternates a push with a reduction, so its peak
depth is two even at 1,999 tokens. A caller that provides just that depth uses
1,997 fewer operand slots in this case. With many consecutive pushes, peak
depth can be Θ(t), so both versions can need linear storage. A caller that
reserves a slot for every token gives up the slot savings. The adaptation also
checks each token and operation, and requires the caller to own the storage.

This is a slot-count comparison. Byte counts depend on the sizes of `int` and
`int32_t` and on the allocation environment. Paired benchmark **Not run**.
Measured speedup and memory reduction are unknown.

## Checks and provenance

Run `make test` from the repository root. The harness checks 2,187 small
expressions, signed division and operand order, exact integer limits, malformed
tokens, arithmetic failures, scratch capacity, guard slots and unchanged
output on failure. The 1,999-token fixture completes with a two-slot stack.

This is an AI-assisted, locally tested adaptation prepared on 12 December 2026.
LeetCode verdict, runtime and memory for this implementation are **Not captured**.
The [historical Accepted C submission](https://leetcode.com/submissions/detail/2033021128/)
shows June 14, 2026 at 22:03 with timezone unspecified. The original practice date
and assistance are unknown. The archived submission is preserved unchanged.

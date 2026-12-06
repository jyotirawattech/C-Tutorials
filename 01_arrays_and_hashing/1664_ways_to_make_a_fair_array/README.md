# Ways to Make a Fair Array

Count the indices whose removal leaves equal sums at even and odd positions.
After a deletion, the elements to its right switch parity.
[Problem 1664](https://leetcode.com/problems/ways-to-make-a-fair-array/)

This C practice adaptation was prepared on 6 December 2026 with AI
assistance. The [historical Accepted C source](../../leetcode/accepted/1664_ways_to_make_a_fair_array/)
was captured on 2 November 2026. Its submission displayed 21 June 2026
at 09:28, with timezone unspecified. The original practice date and original
assistance are unknown.

## How the balances work

A range's balance adds values at even original indices and subtracts values
at odd original indices. Before considering index `i`, the prefix holds the
balance strictly to its left. The suffix holds the balance from `i` onward.

Remove the current value's contribution from the suffix. Deletion flips the
parity of the remaining suffix, so its contribution to the new balance is
the negative of its original balance. The new balance is zero exactly when
the prefix and suffix balances are equal. Add the current value's contribution
to the prefix before moving to the next index.

The caller owns a read-only `int32_t` input span and a separate output count.
An empty span gives zero possible removals and may use a null input.
The function rejects missing required pointers, lengths above `INT32_MAX`
and unrepresentable array byte sizes before writing the output. With that
length bound, every intermediate balance has magnitude at most
`n × 2³¹ < 2⁶²`, which fits in `int64_t`.

## Comparison with the archived four sums

Let `n` be the array length. Compare valid shared inputs for which the
archived integer lengths and arithmetic fit. Its baseline keeps separate even
and odd sums on the left and right, then reconstructs the two totals for
each deletion.

| Dimension | Archived four parity sums | Two alternating balances |
| --- | --- | --- |
| Time | Θ(n) for positive n | Θ(n) for positive n |
| Extra space | Θ(1), with four running parity sums | Θ(1), with two running balances |
| Source-level balance additions and subtractions | `n` to initialize, then four per element | `n` to initialize, then two per element |

At `n = 1,024`, the model counts 5,120 parity-sum additions or subtractions
for the archived code and 3,072 balance additions or subtractions for this
version. The two saved operations per element come from comparing the
balances directly. Both scan the input twice. The comparison excludes
loop control, parity and equality checks, and updates to the answer count.
Compiler optimizations and machine execution costs are outside this model.

The signed balance makes the parity flip implicit, so the explanation depends
on the original-index sign convention. The archived version exposes the
individual parity sums explicitly.

Platform verdict, runtime, memory and Beats for this adaptation are
**Not captured**. Paired benchmark **Not run**. Measured gains are unknown.

## Try it

Run `make test` from the repository root. The standalone harness checks
5,461 short arrays against an oracle that removes each element and recomputes
parity at the new positions. Separate assertions cover repeated values,
signed extrema, empty input, invalid arguments and an unchanged output on
rejection.

# 1032. Stream of Characters

After each new character, check whether any dictionary word ends at the
current stream position. [LeetCode problem](https://leetcode.com/problems/stream-of-characters/)

## Approach

Build a forward trie of the dictionary. A state represents the longest
suffix of the stream seen so far that is also a trie prefix. Its failure
link points to the longest proper suffix that is a trie prefix. During
breadth-first construction, fill each missing transition from the
already completed row of the failure state.

A state matches if its trie prefix ends a word or its failure chain
contains a word ending. The second check is folded into a flag during
construction. For example, with `he` and `sher` in the dictionary, the
state for `she` matches through its suffix `he`. After construction a
valid character takes one table transition and reads one flag. The
matcher keeps the current state and does not retain previous characters.

Start with `StreamAutomaton automaton = {0}`. Pass NUL-terminated,
nonempty ASCII lowercase words to `stream_automaton_build`. An empty
dictionary is allowed and never matches. A successful rebuild resets
the stream. Invalid input or an allocation failure preserves any
previous match state and table. A query returns whether it was accepted
and writes the match to its output argument. Bytes outside ASCII `a`
through `z` are rejected. They neither advance nor reset the stream.
The caller owns the handle and releases it with `stream_automaton_destroy`.
The dictionary is read during construction only.

## Comparison

The baseline is the **reversed trie and retained stream** in the
[archived C submission](../../leetcode/accepted/1032_stream_of_characters/submission.c).
On inputs shared by both designs, let `D` be the number of words, `S`
their total length, `U` the number of used forward trie states including
the root, `L` the longest word length, `t` the current stream length
and `A = 26` the alphabet size.

| Dimension | Archived reverse trie | Completed forward transitions |
| --- | --- | --- |
| Construction work | Θ(S + D) dictionary work, plus zero initialization of the fixed trie capacity | Θ(S + D + A(S + 1) + AU) for validation, table initialization, insertion and transition completion |
| Query work | O(1 + min(t, L)), with an early exit at a match or missing edge | Θ(1) per valid byte |
| Requested retained arrays | 400,005 trie nodes and 40,005 stream bytes | S + 1 nodes with A transitions and one match flag per node. No stream buffer |
| Temporary construction arrays | No traversal queue | U − 1 breadth-first records holding state and failure indices |

With one dictionary word of twenty `a` characters and 1,000 incoming
`a` characters, the reverse trie visits `min(t, 20)` edges at each
query. It visits 19,810 edges in total. The completed table takes 1,000
transitions and returns the same suffix decisions. These are modeled
logical transition counts. They exclude construction and do not measure
wall time.

Preparation fills a row for each used state and temporarily keeps
failure information. The new table reserves by total dictionary length,
so shared prefixes and duplicate words can leave unused storage.
Each state uses `size_t` transition indices, which can be wider than
the archive's `int` indices. Small datasets can save array storage.
Large dictionaries and short streams can favor the archived query
pattern when most queries stop after only one edge. No paired timing or
peak-memory benchmark was run.

## Checks and provenance

Run `make test` from the repository root. The harness compares
49,216 suffix decisions with a direct oracle across short streams and
dictionary subsets. It checks failure-chain matches, empty and invalid
inputs, failure of each allocation, a failed rebuild preserving an
active stream, and a sequence of 50,000 characters.

This is an AI-assisted C practice adaptation prepared on 25 December
2026. Its LeetCode verdict, runtime and memory are **Not captured**.
The historical
[Accepted C submission](https://leetcode.com/submissions/detail/2029357663/)
shows 11 June 2026 at 11:36 with timezone unspecified in the 2 November
2026 capture. The original practice date and assistance are unknown.

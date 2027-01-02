<div align="center">

# C-Tutorials 💻

### C11 algorithms, memory ownership and tested data structures

<p align="center">
  <em>Practice solutions with local explanations and standalone tests. Original practice dates and platform acceptance remain unverified unless an entry records actual evidence.</em>
</p>

[![C11](https://img.shields.io/badge/Language-C11-00599C?style=flat-square&logo=c)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
[![Compiler](https://img.shields.io/badge/Compiler-Clang%20%2F%20GCC-green?style=flat-square)](https://clang.llvm.org)
[![Sanitizer](https://img.shields.io/badge/Checks-UBSan%20%2B%20optional%20ASan-blueviolet?style=flat-square)](https://clang.llvm.org)


</div>

[LeetCode profile](https://leetcode.com/u/user0592I/) · [All 83 accepted C solutions](leetcode/README.md)

The accepted-source archive contains one verified submission per solved problem,
with original code, problem/submission links, dates, explanations and source-review
notes. The forty-two standalone practice examples below are a separate, partly
overlapping collection. The archive count includes only verified Accepted sources.

Each archived solution also explains its [comparison with a named baseline](docs/comparison-guidance.md):
what work or storage changes, why, the conditions and trade-offs, and the dated
LeetCode runtime/memory displays. Platform `Beats` values and theoretical bounds
are kept separate from measured gains; no new paired benchmark is claimed.

---

## 🎯 Motivation & Engineering Philosophy

Solving algorithmic problems in high-level languages often masks the true mechanics of computer systems. In Python, Java, or modern C++, associative lookups and dynamic arrays are hidden behind abstractions like `std::unordered_map` or `vector`.

In **pure C (C11)** systems programming:
1. **No Built-in Containers**: You build hash tables, doubly linked lists, tries, ring buffers, and trees directly on bare pointers and memory blocks.
2. **Explicit Memory Ownership**: Explain allocation, ownership and cleanup, then exercise relevant paths in tests.
3. **Reasoned Trade-offs**: Explain the data-structure choice and its time/space assumptions; performance measurements require a separate benchmark.
4. **Bounded Validation**: Each solution has standalone assertions. The runner enables fail-fast UBSan, supports optional ASan, and reports separate leak-detector checks or skips. Passing exercised cases does not prove memory safety for every input.

---

## 📚 Standalone Practice Examples & Patterns

| # | Problem | Category | Core Pattern & Data Structure | Time | Space | Verification |
| :-: | :--- | :--- | :--- | :-: | :-: | :-: |
| **0001** | [**Two Sum**](01_arrays_and_hashing/0001_two_sum) | Arrays & Hashing | Custom Hash Table with Separate Chaining | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Local assertions |
| **0003** | [**Longest Substring Without Repeating Characters**](02_two_pointers_and_strings/0003_longest_substring_without_repeating_characters) | Two Pointers & Strings | Sliding Window + Direct ASCII Indexing (Zero Heap) | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Local assertions |
| **0020** | [**Valid Parentheses**](02_two_pointers_and_strings/0020_valid_parentheses) | Strings & Stack | Bounded LIFO Stack with Early Exit | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Local assertions |
| **0021** | [**Merge Two Sorted Lists**](03_linked_lists/0021_merge_two_sorted_lists) | Linked Lists | Sentinel Stack Dummy Node & In-Place Splicing | $\mathcal{O}(M+N)$ | $\mathcal{O}(1)$ | Local assertions |
| **0022** | [**Generate Parentheses**](04_trees_and_graphs/0022_generate_parentheses) | Backtracking | Borrowed-buffer visitor with early stop | $\mathcal{O}(C_N(N+1))$ full visit with per-word processing | $\mathcal{O}(N+1)$ working memory | Locally tested adaptation; Accepted not captured |
| **0027** | [**Remove Element**](01_arrays_and_hashing/0027_remove_element) | Two Pointers | Unordered hole filling with fewer source-level writes on some inputs | $\Theta(N+1)$ | $\Theta(1)$ | Locally tested adaptation; Accepted not captured |
| **0033** | [**Search in Rotated Sorted Array**](06_binary_search_and_bits/0033_search_in_rotated_sorted_array) | Binary Search | Checked borrowed view with a reusable pivot | $\Theta(N)$ preparation, $\mathcal{O}(\log(N+1))$ per search | $\Theta(1)$ auxiliary | Locally tested adaptation; Accepted not captured |
| **0041** | [**First Missing Positive**](01_arrays_and_hashing/0041_first_missing_positive) | Arrays & Hashing | Read-only scan with packed membership | $\Theta(N)$ | $\lceil N/\mathrm{CHAR\_BIT}\rceil$ caller bytes | Locally tested adaptation; Accepted not captured |
| **0083** | [**Remove Duplicates from Sorted List**](03_linked_lists/0083_remove_duplicates_from_sorted_list) | Linked Lists | Stable partition of borrowed duplicate nodes | $\Theta(N+1)$ | $\Theta(1)$ auxiliary | Locally tested adaptation; Accepted not captured |
| **0084** | [**Largest Rectangle in Histogram**](02_two_pointers_and_strings/0084_largest_rectangle_in_histogram) | Arrays & Monotonic Stacks | Coalesced heights and caller-owned scratch | $\mathcal{O}(N)$ | $\mathcal{O}(C)$ caller scratch (worst case $C=N$) | Locally tested adaptation; Accepted not captured |
| **0088** | [**Merge Sorted Array**](01_arrays_and_hashing/0088_merge_sorted_array) | Arrays | Checked backward merge with an ordered-run fast path | $\Theta(M+N+1)$ worst case | $\Theta(1)$ auxiliary | Locally tested adaptation; Accepted not captured |
| **0121** | [**Best Time to Buy and Sell Stock**](01_arrays_and_hashing/0121_best_time_to_buy_and_sell_stock) | Arrays | Running Prefix Minimum | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Accepted source + local assertions/oracle |
| **0136** | [**Single Number**](06_binary_search_and_bits/0136_single_number) | Bit Manipulation | Bitwise XOR Streaming Accumulator | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Local assertions |
| **0141** | [**Linked List Cycle**](03_linked_lists/0141_linked_list_cycle) | Linked Lists | Floyd's Cycle-Finding Algorithm (Tortoise & Hare) | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Local assertions |
| **0146** | [**LRU Cache**](05_systems_data_structures/0146_lru_cache) | Systems Data Structures | Doubly Linked List with Sentinels + Hash Table | $\mathcal{O}(1)$ | $\mathcal{O}(K)$ | Local assertions |
| **0147** | [**Insertion Sort List**](03_linked_lists/0147_insertion_sort_list) | Linked Lists | Stable insertion with a sorted-tail check | $\Theta(N^2)$ worst case, $\Theta(N)$ on sorted input | $\Theta(1)$ | Locally tested adaptation; Accepted not captured |
| **0150** | [**Evaluate Reverse Polish Notation**](05_systems_data_structures/0150_evaluate_reverse_polish_notation) | Systems Data Structures | Checked evaluator with caller-owned operand stack | $\Theta(T+L)$ | $\Theta(C)$ caller scratch | Locally tested adaptation; Accepted not captured |
| **0189** | [**Rotate Array**](01_arrays_and_hashing/0189_rotate_array) | Arrays | Three in-place reversals | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Locally tested adaptation; Accepted not captured |
| **0198** | [**House Robber**](01_arrays_and_hashing/0198_house_robber) | Dynamic Programming | Checked rolling totals with explicit overflow failure | $\Theta(N+1)$ | $\Theta(1)$ | Locally tested adaptation; Accepted not captured |
| **0200** | [**Number of Islands**](04_trees_and_graphs/0200_number_of_islands) | Grid Connectivity | Read-only row scan with compact component labels | $\mathcal{O}(RC\log(C+1)+1)$ | $\Theta(C)$ auxiliary on nonempty grids | Locally tested adaptation; Accepted not captured |
| **0206** | [**Reverse Linked List**](03_linked_lists/0206_reverse_linked_list) | Linked Lists | In-Place Three-Pointer Rewiring | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Local assertions |
| **0207** | [**Course Schedule: checked graph practice**](04_trees_and_graphs/0207_course_schedule) | Trees & Graphs | Kahn traversal on compact edge slices with checked allocations | $\mathcal{O}(V+E)$ | $\mathcal{O}(V+E)$ | Locally tested adaptation; Accepted not captured |
| **0208** | [**Implement Trie (Prefix Tree)**](04_trees_and_graphs/0208_implement_trie) | Trees & Routing Tables | 26-ary Trie with Direct Indexing & Post-Order Teardown | $\mathcal{O}(L)$ | $\mathcal{O}(N \times \Sigma)$ | Local assertions |
| **0215** | [**Kth Largest Element in an Array**](01_arrays_and_hashing/0215_kth_largest_element_in_an_array) | Arrays | Caller-supplied min-heap and read-only input | $\mathcal{O}(N+(N-K)\log(K+1))$ | $\mathcal{O}(K)$ | Locally tested adaptation; Accepted not captured |
| **0217** | [**Contains Duplicate**](01_arrays_and_hashing/0217_contains_duplicate) | Arrays & Hashing | Checked comparison with a sorted copy | $O(T_{sort}(N)+N)$ | $S_{sort}(N)+O(N)$ | Locally tested adaptation; Accepted not captured |
| **0226** | [**Invert Binary Tree**](04_trees_and_graphs/0226_invert_binary_tree) | Trees & Graphs | Recursive Child Pointer Swapping | $\mathcal{O}(N)$ | $\mathcal{O}(H)$ | Local assertions |
| **0232** | [**Implement Queue using Stacks**](05_systems_data_structures/0232_implement_queue_using_stacks) | Systems Data Structures | Two checked stacks in one caller-owned buffer | $\Theta(1)$ amortized, $\Theta(C+1)$ worst case for peek or dequeue | $\Theta(C)$ caller storage | Locally tested adaptation; Accepted not captured |
| **0352** | [**Data Stream as Disjoint Intervals**](05_systems_data_structures/0352_data_stream_as_disjoint_intervals) | Systems Data Structures | Sorted maximal intervals with direct snapshots | $\mathcal{O}(I+1)$ worst-case update and snapshot | $\Theta(C)$ caller storage + output | Locally tested adaptation; Accepted not captured |
| **0355** | [**Design Twitter: corrected practice**](05_systems_data_structures/0355_design_twitter) | Systems Data Structures | Ring buffers + correct partial newest-first ordering | $\mathcal{O}(U+10T)$ feed | $\mathcal{O}(UK)$ allocated feed workspace | Locally tested adaptation; Accepted not captured |
| **0373** | [**Find K Pairs with Smallest Sums**](05_systems_data_structures/0373_find_k_pairs_with_smallest_sums) | Heaps | Shorter-array frontier with one root repair | $\mathcal{O}(H+P\log(H+1))$ | $\Theta(H)$ caller scratch + output | Locally tested adaptation; Accepted not captured |
| **0432** | [**All O`one: ownership practice**](05_systems_data_structures/0432_all_oone_data_structure) | Systems Data Structures | Hash index + ordered buckets; checked updates and complete teardown | Expected $\mathcal{O}(1)$ update; worst $\mathcal{O}(K)$ | $\mathcal{O}(H+K+B)$ | Locally tested adaptation; Accepted not captured |
| **0448** | [**Find All Numbers Disappeared in an Array**](01_arrays_and_hashing/0448_find_all_numbers_disappeared_in_an_array) | Arrays | Restored sign markers and exact output allocation | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ auxiliary + output | Locally tested adaptation; Accepted not captured |
| **0460** | [**LFU Cache: checked ownership practice**](05_systems_data_structures/0460_lfu_cache) | Systems Data Structures | Direct key/frequency tables + per-frequency LRU; checked resource preparation and full teardown | $\mathcal{O}(1)$ domain-bounded get/put | $\Theta(K+F+N+B)$ including retained lists | Locally tested adaptation; Accepted not captured |
| **0493** | [**Reverse Pairs**](07_divide_and_conquer/0493_reverse_pairs) | Divide & Conquer | Alternating merge buffers and read-only input | $\mathcal{O}(N\log N)$ | $\mathcal{O}(N)$ | Locally tested adaptation; Accepted not captured |
| **0633** | [**Sum of Square Numbers**](06_binary_search_and_bits/0633_sum_of_square_numbers) | Two Pointers | Integer Square Root and Incremental Squares | $\Theta(\sqrt{c}+1)$ worst case | $\Theta(1)$ | Local assertions |
| **0686** | [**Repeated String Match**](02_two_pointers_and_strings/0686_repeated_string_match) | Strings | KMP over virtual repeats | $\mathcal{O}(N+M+1)$ | $\Theta(M)$ prefix storage for nonempty search | Locally tested adaptation; Accepted not captured |
| **0704** | [**Binary Search**](06_binary_search_and_bits/0704_binary_search) | Binary Search | Overflow-Safe Midpoint Calculation `low + (high-low)/2` | $\mathcal{O}(\log N)$ | $\mathcal{O}(1)$ | Local assertions |
| **0739** | [**Daily Temperatures: output reuse practice**](02_two_pointers_and_strings/0739_daily_temperatures) | Arrays & Monotonic Stacks | Pending links in unfinished answer slots | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ auxiliary + output | Locally tested adaptation; Accepted not captured |
| **0932** | [**Beautiful Array: checked allocation practice**](07_divide_and_conquer/0932_beautiful_array) | Divide & Conquer | Iterative parity expansion with checked allocation and partial-failure cleanup | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ scratch + output | Locally tested adaptation; Accepted not captured |
| **1071** | [**Greatest Common Divisor of Strings**](02_two_pointers_and_strings/1071_greatest_common_divisor_of_strings) | Strings | GCD-length prefix check with borrowed result | $\mathcal{O}(N+M)$ | $\mathcal{O}(1)$ | Locally tested adaptation; Accepted not captured |
| **0994** | [**Rotting Oranges**](04_trees_and_graphs/0994_rotting_oranges) | Graphs | Multi-source BFS with minute boundaries and read-only input | $\Theta(RC)$ | $\Theta(RC)$ caller scratch | Locally tested adaptation; Accepted not captured |
| **1032** | [**Stream of Characters**](04_trees_and_graphs/1032_stream_of_characters) | Strings & Tries | Precomputed suffix transitions | $\Theta(1)$ valid query after setup | Dictionary-sized automaton | Locally tested adaptation; Accepted not captured |
| **1046** | [**Last Stone Weight**](05_systems_data_structures/1046_last_stone_weight) | Systems Data Structures | Descending weight counts and equal-pair parity | $\Theta(N+W+1)$ | $\Theta(W+1)$ caller scratch | Locally tested adaptation; Accepted not captured |
| **1200** | [**Minimum Absolute Difference**](01_arrays_and_hashing/1200_minimum_absolute_difference) | Arrays & Sorting | Adjacent gaps after sorting with one contiguous output allocation | $T_{sort}(N)+\Theta(N+1)$ | $S_{sort}(N)+\Theta(1)$ auxiliary + output | Locally tested adaptation; Accepted not captured |
| **1365** | [**How Many Numbers Are Smaller Than the Current Number**](01_arrays_and_hashing/1365_how_many_numbers_are_smaller_than_the_current_number) | Arrays & Sorting | Heapsort and equal-value ranks for signed keys | $\Theta(N\log(N+1))$ worst case | $\Theta(N)$ scratch + output | Locally tested adaptation; Accepted not captured |
| **1441** | [**Build an Array With Stack Operations**](05_systems_data_structures/1441_build_an_array_with_stack_operations) | Systems Data Structures | Validated pull iterator for stack operations | $\Theta(K+R)$ for an R-operation prefix | $\Theta(1)$ iterator state | Locally tested adaptation; Accepted not captured |
| **1476** | [**Subrectangle Queries**](05_systems_data_structures/1476_subrectangle_queries) | Systems Data Structures | Eager writes to caller-owned row-major storage | $\Theta(A)$ update, $\Theta(1)$ read | $\Theta(1)$ auxiliary | Locally tested adaptation; Accepted not captured |
| **1578** | [**Minimum Time to Make Rope Colorful**](01_arrays_and_hashing/1578_minimum_time_to_make_rope_colorful) | Arrays & Greedy | Checked read-only scan with a running maximum per color run | $\Theta(N+1)$ | $\Theta(1)$ auxiliary | Locally tested adaptation; Accepted not captured |
| **1664** | [**Ways to Make a Fair Array**](01_arrays_and_hashing/1664_ways_to_make_a_fair_array) | Arrays & Prefix Sums | Alternating prefix and suffix balances | $\Theta(N)$ | $\Theta(1)$ auxiliary | Locally tested adaptation; Accepted not captured |
| **1768** | [**Merge Strings Alternately**](02_two_pointers_and_strings/1768_merge_strings_alternately) | Two Pointers & Strings | Explicit byte lengths and caller-owned output | $\Theta(M+N+1)$ | $\Theta(1)$ auxiliary + output | Locally tested adaptation; Accepted not captured |
| **2073** | [**Time Needed to Buy Tickets**](01_arrays_and_hashing/2073_time_needed_to_buy_tickets) | Arrays | Capped turn counts with checked 64-bit sum | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Locally tested adaptation; Accepted not captured |
| **2080** | [**Range Frequency Queries**](05_systems_data_structures/2080_range_frequency_queries) | Systems Data Structures | Packed per-value index with one allocation | $\Theta(N+V)$ build, $\mathcal{O}(1+\log(F+1))$ query | $\Theta(N+V)$ | Locally tested adaptation; Accepted not captured |
| **2144** | [**Minimum Cost of Buying Candies With Discount**](01_arrays_and_hashing/2144_minimum_cost_of_buying_candies_with_discount) | Arrays & Greedy | Bounded price histogram with discount phase carried across buckets | $\Theta(N+V)$ | $\Theta(V)$ auxiliary | Locally tested adaptation; Accepted not captured |
| **3532** | [**Path Existence Queries in a Graph I**](04_trees_and_graphs/3532_path_existence_queries_in_a_graph_i) | Graph Connectivity | Sparse sorted gap boundaries | $\Theta(N+1)$ build and $\mathcal{O}(1+\log(B+1))$ per query | $\Theta(B)$ boundary storage | Locally tested adaptation; Accepted not captured |

---

## 🛠️ Repository Layout

```text
C-Tutorials/
├── Makefile                               # Unified test runner and build orchestrator
├── README.md                              # Repository overview and problem matrix
├── scripts/
│   └── run_tests.sh                       # Test execution and detector result reporting
├── 01_arrays_and_hashing/
│   ├── 0001_two_sum/
│   ├── 0027_remove_element/
│   ├── 0088_merge_sorted_array/
│   ├── 0121_best_time_to_buy_and_sell_stock/
│   ├── 0189_rotate_array/
│   ├── 0198_house_robber/
│   ├── 0215_kth_largest_element_in_an_array/
│   ├── 0448_find_all_numbers_disappeared_in_an_array/
│   ├── 1200_minimum_absolute_difference/
│   ├── 1578_minimum_time_to_make_rope_colorful/
│   ├── 2073_time_needed_to_buy_tickets/
│   └── 2144_minimum_cost_of_buying_candies_with_discount/
├── 02_two_pointers_and_strings/
│   ├── 0003_longest_substring_without_repeating_characters/
│   ├── 0020_valid_parentheses/
│   ├── 0739_daily_temperatures/
│   └── 1071_greatest_common_divisor_of_strings/
├── 03_linked_lists/
│   ├── 0021_merge_two_sorted_lists/
│   ├── 0083_remove_duplicates_from_sorted_list/
│   ├── 0141_linked_list_cycle/
│   ├── 0147_insertion_sort_list/
│   └── 0206_reverse_linked_list/
├── 04_trees_and_graphs/
│   ├── 0207_course_schedule/
│   ├── 0208_implement_trie/
│   └── 0226_invert_binary_tree/
├── 05_systems_data_structures/
│   ├── 0146_lru_cache/
│   ├── 0150_evaluate_reverse_polish_notation/
│   ├── 0232_implement_queue_using_stacks/
│   ├── 0355_design_twitter/
│   ├── 0432_all_oone_data_structure/
│   ├── 0460_lfu_cache/
│   └── 1441_build_an_array_with_stack_operations/
├── 06_binary_search_and_bits/
│   ├── 0136_single_number/
│   ├── 0633_sum_of_square_numbers/
│   └── 0704_binary_search/
└── 07_divide_and_conquer/
    ├── 0493_reverse_pairs/
    └── 0932_beautiful_array/
```

---

## Building and running tests

Requires Bash, Make, and a C11 compiler with UBSan support (Clang is the default).
No external problem-platform access or package download is needed.

```bash
make test
```

This runs the runner's negative regressions, then compiles and executes thirty-nine
standalone practice implementations with strict warnings and fail-fast UBSan. If Apple's `leaks`
tool is present, it runs a separate plain binary. Any nonzero leak-detector exit
fails; a missing detector is explicitly skipped and is not a leak-free result.

On a supported AddressSanitizer runtime:

```bash
SANITIZERS=address,undefined make test
```

ASan is a separate mode; do not infer that it ran from a default test pass.
`LEAK_CHECK=required make test` requires the separate detector;
`LEAK_CHECK=skip make test` explicitly skips it while keeping sanitizer checks.
Some legacy solution messages say “zero leaks”; only the runner's actual detector
result establishes which check executed.

The local candidate was checked on 2 November 2026 using Apple Clang 17 on
macOS 27.2: all eleven solutions passed with UBSan, and all eleven `leaks`
invocations exited successfully. The detector printed restricted-process notices;
these observations are bounded local checks, not a universal no-leak guarantee.
The optional ASan runtime hung on this host and was terminated without claiming
a pass. CI is configured for ASan plus UBSan on Linux and UBSan on macOS;
check the [actual workflow results](https://github.com/jyotirawattech/C-Tutorials/actions)
for the revision being reviewed.

The 0121 archive was additionally validated locally on 2 November 2026: all twelve
solution harnesses and six runner regressions passed with fail-fast UBSan. Its
tests include eleven fixed cases, 1024 deterministic comparisons with a brute-force
oracle, and a maximum-length input. Twelve separate `leaks` invocations returned
zero with the same restricted-process notices; ASan was not run for this addition.

The separately labelled [355 adaptation](05_systems_data_structures/0355_design_twitter/README.md)
repairs the documented feed-order counterexample and adds independent oracle
checks. Its platform acceptance and judge measurements are Not captured; it
does not replace or add to the 83 historical Accepted sources.

The separately labelled [432 ownership adaptation](05_systems_data_structures/0432_all_oone_data_structure/README.md)
keeps the hash/bucket design while adding complete teardown, partial-constructor
cleanup and failure-atomic checked updates. Its deterministic teardown-only
fixture retains six tracked blocks under the historical four-free body and zero
under the repair; it claims no measured runtime or RSS gain. Its local assertions
include 8,000 oracle operations. Platform acceptance is Not captured, and the
historical Accepted source remains unchanged.

The separately labelled [460 LFU adaptation](05_systems_data_structures/0460_lfu_cache/README.md)
keeps the fixed direct-index domains and per-frequency LRU lists, including retained
empty lists. Checked operations prepare resources before changing values, recency
or eviction; complete teardown releases nodes and list storage. Its teardown-only
fixture retains twelve tracked blocks under the historical outer-free body and
zero under the repair. The notes explain the table-scan cost and domain limits;
no timed speedup, RSS reduction or new Accepted solve is claimed.

The separately labelled [932 checked allocation practice](07_divide_and_conquer/0932_beautiful_array/README.md)
keeps the two-buffer parity algorithm while adding explicit failure status, cleared
outputs and cleanup after a partial allocation failure. Its controlled original-source
fixture retains one requested allocation at either failed return; the checked path
retains zero. The harness then reclaims the historical fixture. Normal O(n) time
and scratch/output storage are unchanged; this is not an RSS or timing gain. The
new API has no captured platform acceptance, and all original archive files remain
unchanged.

## Daily practice, notes and provenance

For the full solved set, open the [83-entry accepted-source catalog](leetcode/README.md).
Run `make test-accepted` to check its metadata, source hashes and isolated C object
compilation. This is separate from the standalone behavioral practice harnesses and
does not claim that every archived algorithm was rerun locally. Historical source
limitations are documented in the [archive review notes](leetcode/review/README.md).

Use the [daily workflow](docs/daily-practice.md) and
[entry template](docs/practice-entry-template.md) for new solutions and meaningful
improvements. Each entry records approach, complexity, edge cases, actual test
results, assistance/provenance and acceptance evidence. Unknown original dates
stay Unknown; publication dates and Git commits use their actual dates.

The catalog describes practice implementations. “Accepted” requires an actual
matching platform receipt. No private chat transcript, full problem statement,
employer source, empty commit or backdated activity is part of this workflow.

---

<div align="center">
  <sub>Maintained by <a href="https://github.com/jyotirawattech">Jyoti Rawat</a> &bull; Systems & Platform Software Engineer &bull; Cisco</sub>
</div>

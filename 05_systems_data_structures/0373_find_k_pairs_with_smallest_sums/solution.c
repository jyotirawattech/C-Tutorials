#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t left;
    size_t right;
} KPair;

typedef struct {
    int64_t sum;
    size_t seed;
    size_t offset;
} PairFrontier;

static size_t min_size(size_t a, size_t b) {
    return a < b ? a : b;
}

static bool frontier_before(PairFrontier a, PairFrontier b) {
    if (a.sum != b.sum) {
        return a.sum < b.sum;
    }
    if (a.seed != b.seed) {
        return a.seed < b.seed;
    }
    return a.offset < b.offset;
}

static void repair_root(PairFrontier *heap, size_t length, PairFrontier replacement) {
    size_t hole = 0;
    while (hole < length / 2) {
        size_t child = 2 * hole + 1;
        if (child + 1 < length && frontier_before(heap[child + 1], heap[child])) {
            ++child;
        }
        if (!frontier_before(heap[child], replacement)) {
            break;
        }
        heap[hole] = heap[child];
        hole = child;
    }
    heap[hole] = replacement;
}

/* Inputs are sorted in nondecreasing order. Writable arguments are disjoint
 * from each other and from the input arrays. Both capacities count elements.
 * Pairs store original indices. Failure leaves the output, scratch and count
 * unchanged. An empty result needs neither output nor scratch storage. */
static bool k_smallest_pairs(const int32_t *left, size_t left_len,
                             const int32_t *right, size_t right_len, size_t k,
                             KPair *out, size_t out_capacity,
                             PairFrontier *scratch, size_t scratch_capacity,
                             size_t *written) {
    if (!written || (left_len && !left) || (right_len && !right) ||
        left_len > SIZE_MAX / sizeof(*left) || right_len > SIZE_MAX / sizeof(*right)) {
        return false;
    }
    if (!k || !left_len || !right_len) {
        *written = 0;
        return true;
    }

    size_t count = k;
    if (left_len <= SIZE_MAX / right_len) {
        count = min_size(k, left_len * right_len);
    }
    size_t seeds = min_size(k, min_size(left_len, right_len));
    if (!out || !scratch || count > out_capacity || seeds > scratch_capacity ||
        count > SIZE_MAX / sizeof(*out) || seeds > SIZE_MAX / sizeof(*scratch)) {
        return false;
    }

    bool left_seeded = left_len <= right_len;
    const int32_t *seed_values = left_seeded ? left : right;
    const int32_t *offset_values = left_seeded ? right : left;
    size_t offset_len = left_seeded ? right_len : left_len;

    /* First pairs are already sorted by sum and seed, which is a valid heap. */
    for (size_t i = 0; i < seeds; ++i) {
        scratch[i] = (PairFrontier){(int64_t)seed_values[i] + offset_values[0], i, 0};
    }

    size_t live = seeds;
    for (size_t i = 0; i < count; ++i) {
        PairFrontier next = scratch[0];
        out[i] = left_seeded ? (KPair){next.seed, next.offset}
                             : (KPair){next.offset, next.seed};
        if (i + 1 == count) {
            break;
        }
        if (next.offset + 1 < offset_len) {
            ++next.offset;
            next.sum = (int64_t)seed_values[next.seed] + offset_values[next.offset];
        } else {
            next = scratch[--live];
        }
        repair_root(scratch, live, next);
    }
    *written = count;
    return true;
}

typedef struct {
    int64_t sum;
    size_t left;
    size_t right;
    size_t seed;
    size_t offset;
} OraclePair;

static int compare_oracle_pairs(const void *first, const void *second) {
    const OraclePair *a = first;
    const OraclePair *b = second;
    if (a->sum != b->sum) {
        return (a->sum > b->sum) - (a->sum < b->sum);
    }
    if (a->seed != b->seed) {
        return (a->seed > b->seed) - (a->seed < b->seed);
    }
    return (a->offset > b->offset) - (a->offset < b->offset);
}

static void check_against_oracle(const int32_t *left, size_t left_len,
                                 const int32_t *right, size_t right_len, size_t k) {
    enum { MAX_TEST_PAIRS = 128, MAX_TEST_SEEDS = 4 };
    OraclePair expected[MAX_TEST_PAIRS];
    KPair out[MAX_TEST_PAIRS];
    PairFrontier scratch[MAX_TEST_SEEDS];
    size_t total = left_len * right_len;
    size_t requested = total < k ? total : k;
    size_t short_len = left_len <= right_len ? left_len : right_len;
    size_t capacity = short_len < k ? short_len : k;
    assert(total <= MAX_TEST_PAIRS && capacity <= MAX_TEST_SEEDS);

    bool left_seeded = left_len <= right_len;
    size_t p = 0;
    for (size_t i = 0; i < left_len; ++i) {
        for (size_t j = 0; j < right_len; ++j) {
            expected[p++] = (OraclePair){(int64_t)left[i] + right[j], i, j,
                                         left_seeded ? i : j, left_seeded ? j : i};
        }
    }
    qsort(expected, total, sizeof(*expected), compare_oracle_pairs);

    size_t written = SIZE_MAX;
    assert(k_smallest_pairs(left, left_len, right, right_len, k, out, requested,
                            scratch, capacity, &written));
    assert(written == requested);
    for (size_t i = 0; i < written; ++i) {
        assert(out[i].left == expected[i].left && out[i].right == expected[i].right);
    }
}

static void test_examples_and_bounds(void) {
    const int32_t left[] = {1, 7, 11};
    const int32_t right[] = {2, 4, 6};
    const int32_t ends[] = {INT32_MIN, 0, INT32_MAX};
    const int32_t tied[] = {0, 0, 0, 0};
    int32_t wide[40];
    for (size_t i = 0; i < sizeof(wide) / sizeof(*wide); ++i) {
        wide[i] = (int32_t)i - INT32_C(20);
    }
    const int32_t narrow[] = {-1, 2};
    check_against_oracle(left, 3, right, 3, 3);
    check_against_oracle(ends, 3, ends, 3, SIZE_MAX);
    check_against_oracle(tied, 4, tied, 3, 2);
    check_against_oracle(wide, 40, narrow, 2, 10);
    check_against_oracle(narrow, 2, wide, 40, 10);
    check_against_oracle(narrow, 2, wide, 40, 81);

    size_t written = SIZE_MAX;
    assert(k_smallest_pairs(NULL, 0, right, 3, SIZE_MAX, NULL, 0, NULL, 0, &written));
    assert(written == 0);
    written = SIZE_MAX;
    assert(k_smallest_pairs(left, 3, right, 3, 0, NULL, 0, NULL, 0, &written));
    assert(written == 0);
}

static void test_invalid_arguments(void) {
    const int32_t values[] = {1, 2};
    KPair out[2] = {{7, 8}, {9, 10}};
    PairFrontier scratch[2] = {{11, 12, 13}, {14, 15, 16}};
    size_t written = 17;
    assert(!k_smallest_pairs(values, 2, values, 2, 2, out, 1, scratch, 2, &written));
    assert(!k_smallest_pairs(values, 2, values, 2, 2, out, 2, scratch, 1, &written));
    assert(!k_smallest_pairs(values, 2, values, 2, 2, NULL, 2, scratch, 2, &written));
    assert(!k_smallest_pairs(values, 2, values, 2, 2, out, 2, NULL, 2, &written));
    assert(!k_smallest_pairs(values, 2, values, 2, 2, out, 2, scratch, 2, NULL));
    assert(!k_smallest_pairs(NULL, 2, values, 2, 2, out, 2, scratch, 2, &written));
    assert(!k_smallest_pairs(values, SIZE_MAX, values, 2, SIZE_MAX, out, 2, scratch, 2, &written));
    assert(written == 17 && out[0].left == 7 && out[0].right == 8 &&
           out[1].left == 9 && out[1].right == 10 &&
           scratch[0].sum == 11 && scratch[0].seed == 12 && scratch[0].offset == 13 &&
           scratch[1].sum == 14 && scratch[1].seed == 15 && scratch[1].offset == 16);
}

static bool fill_sorted_input(int32_t *values, size_t length, size_t encoding) {
    const int32_t alphabet[] = {-3, 0, 3};
    for (size_t i = 0; i < length; ++i) {
        values[i] = alphabet[encoding % 3];
        encoding /= 3;
        if (i > 0 && values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

static void test_exhaustive_sorted_inputs(void) {
    int32_t left[4];
    int32_t right[4];
    size_t checks = 0;
    for (size_t m = 1, m_codes = 3; m <= 4; ++m, m_codes *= 3) {
        for (size_t n = 1, n_codes = 3; n <= 4; ++n, n_codes *= 3) {
            for (size_t a = 0; a < m_codes; ++a) {
                if (!fill_sorted_input(left, m, a)) {
                    continue;
                }
                for (size_t b = 0; b < n_codes; ++b) {
                    if (!fill_sorted_input(right, n, b)) {
                        continue;
                    }
                    for (size_t k = 0; k <= m * n + 1; ++k) {
                        check_against_oracle(left, m, right, n, k);
                        ++checks;
                    }
                }
            }
        }
    }
    assert(checks == 13337);
}

int main(void) {
    test_examples_and_bounds();
    test_invalid_arguments();
    test_exhaustive_sorted_inputs();
    puts("Smallest pair sums frontier tests passed.");
    return 0;
}

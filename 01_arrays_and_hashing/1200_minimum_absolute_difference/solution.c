#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int low;
    int high;
} MinimumDifferencePair;

typedef struct {
    MinimumDifferencePair *pairs;
    size_t count;
} MinimumDifferenceResult;

static int compare_ints(const void *first, const void *second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;
    return (left > right) - (left < right);
}

_Static_assert(UINT_MAX / 2u >= (unsigned int)INT_MAX,
               "unsigned int must hold the full signed int gap");

/* For low <= high, the exact difference fits in unsigned int. */
static unsigned int ordered_gap(int low, int high)
{
    return (unsigned int)high - (unsigned int)low;
}

static bool minimum_difference_with_allocator(int *values, size_t count,
                                               MinimumDifferenceResult *result,
                                               void *(*allocate)(size_t))
{
    if (result == NULL || count > SIZE_MAX / sizeof(*values)
        || (count != 0 && values == NULL)) {
        return false;
    }
    if (count < 2) {
        *result = (MinimumDifferenceResult){NULL, 0};
        return true;
    }

    qsort(values, count, sizeof(*values), compare_ints);
    unsigned int minimum_gap = UINT_MAX;
    size_t pair_count = 0;
    for (size_t index = 1; index < count; ++index) {
        const unsigned int gap = ordered_gap(values[index - 1], values[index]);
        if (gap < minimum_gap) {
            minimum_gap = gap;
            pair_count = 1;
        } else if (gap == minimum_gap) {
            ++pair_count;
        }
    }

    MinimumDifferencePair *pairs;
    if (pair_count > SIZE_MAX / sizeof(*pairs)) {
        return false;
    }
    pairs = allocate(pair_count * sizeof(*pairs));
    if (pairs == NULL) {
        return false;
    }

    size_t next_pair = 0;
    for (size_t index = 1; index < count; ++index) {
        if (ordered_gap(values[index - 1], values[index]) == minimum_gap) {
            pairs[next_pair++] = (MinimumDifferencePair){values[index - 1], values[index]};
        }
    }
    *result = (MinimumDifferenceResult){pairs, pair_count};
    return true;
}

/* values and result must be disjoint. On success free(result->pairs) once.
 * Failure preserves result. The input may already be sorted.
 */
bool minimum_absolute_difference(int *values, size_t count, MinimumDifferenceResult *result)
{
    return minimum_difference_with_allocator(values, count, result, malloc);
}

enum { ORACLE_LIMIT = 6 };
static const int keys[] = {-7, -2, 0, 3, 8};

static size_t expect_from_counts(const size_t *counts, MinimumDifferencePair *pairs)
{
    const size_t key_count = sizeof(keys) / sizeof(keys[0]);
    size_t next = 0;
    for (size_t key = 0; key < key_count; ++key) {
        for (size_t occurrence = 1; occurrence < counts[key]; ++occurrence) {
            pairs[next++] = (MinimumDifferencePair){keys[key], keys[key]};
        }
    }
    if (next != 0) {
        return next;
    }

    /* Try all distinct-key pairs for the positive-gap case. */
    int best = INT_MAX;
    for (size_t low = 0; low < key_count; ++low) {
        if (counts[low] == 0) {
            continue;
        }
        for (size_t high = low + 1; high < key_count; ++high) {
            if (counts[high] == 0) {
                continue;
            }
            const int gap = keys[high] - keys[low];
            if (gap < best) {
                best = gap;
                next = 0;
            }
            if (gap == best) {
                pairs[next++] = (MinimumDifferencePair){keys[low], keys[high]};
            }
        }
    }
    return next;
}

static size_t check_short_arrays(void)
{
    const size_t key_count = sizeof(keys) / sizeof(keys[0]);
    size_t cases = 0;
    size_t arrangements = 1;
    for (size_t length = 0; length <= ORACLE_LIMIT; ++length) {
        for (size_t encoding = 0; encoding < arrangements; ++encoding) {
            size_t counts[sizeof(keys) / sizeof(keys[0])] = {0};
            int values[ORACLE_LIMIT] = {0};
            size_t digits = encoding;
            for (size_t index = 0; index < length; ++index) {
                const size_t key = digits % key_count;
                digits /= key_count;
                values[index] = keys[key];
                ++counts[key];
            }

            MinimumDifferencePair expected[ORACLE_LIMIT];
            const size_t expected_count = expect_from_counts(counts, expected);
            MinimumDifferenceResult result;
            assert(minimum_absolute_difference(values, length, &result));
            assert(result.count == expected_count);
            assert((result.pairs == NULL) == (expected_count == 0));
            for (size_t index = 0; index < expected_count; ++index) {
                assert(result.pairs[index].low == expected[index].low);
                assert(result.pairs[index].high == expected[index].high);
            }
            size_t sorted_index = 0;
            for (size_t key = 0; key < key_count; ++key) {
                for (size_t repeat = 0; repeat < counts[key]; ++repeat) {
                    assert(values[sorted_index++] == keys[key]);
                }
            }
            free(result.pairs);
            ++cases;
        }
        arrangements *= key_count;
    }
    return cases;
}

static size_t requested_bytes;

static void *decline_allocation(size_t bytes)
{
    requested_bytes = bytes;
    return NULL;
}

int main(void)
{
    int endpoints[] = {INT_MAX, INT_MIN};
    MinimumDifferenceResult result;
    assert(minimum_absolute_difference(endpoints, 2, &result));
    assert(result.count == 1 && result.pairs[0].low == INT_MIN
           && result.pairs[0].high == INT_MAX);
    free(result.pairs);

    int tied[] = {-2, INT_MAX, INT_MIN, -1, 0};
    assert(minimum_absolute_difference(tied, 5, &result));
    assert(result.count == 2 && result.pairs[0].low == -2 && result.pairs[0].high == -1
           && result.pairs[1].low == -1 && result.pairs[1].high == 0);
    free(result.pairs);

    int values[] = {3, 1, 2};
    MinimumDifferencePair sentinel = {7, 8};
    result = (MinimumDifferenceResult){&sentinel, 1};
    assert(!minimum_absolute_difference(NULL, 1, &result));
    if (sizeof(values[0]) > 1) {
        assert(!minimum_absolute_difference(values, SIZE_MAX / sizeof(values[0]) + 1,
                                            &result));
    }
    assert(!minimum_absolute_difference(values, 3, NULL));
    assert(values[0] == 3 && values[1] == 1 && values[2] == 2);
    assert(result.pairs == &sentinel && result.count == 1);
    assert(!minimum_difference_with_allocator(values, 3, &result, decline_allocation));
    assert(requested_bytes == 2 * sizeof(MinimumDifferencePair));
    assert(result.pairs == &sentinel && result.count == 1);
    assert(values[0] == 1 && values[1] == 2 && values[2] == 3);

    requested_bytes = 0;
    assert(minimum_difference_with_allocator(NULL, 0, &result, decline_allocation));
    assert(result.pairs == NULL && result.count == 0 && requested_bytes == 0);
    assert(minimum_difference_with_allocator(values, 1, &result, decline_allocation));
    assert(result.pairs == NULL && result.count == 0 && requested_bytes == 0);

    const size_t cases = check_short_arrays();
    assert(cases == 19531);
    printf("PASS: %zu exhaustive minimum-gap cases and allocation failure\n", cases);
    return 0;
}

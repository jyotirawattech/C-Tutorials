#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int compare_ints(const void *left, const void *right)
{
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

/* Input, scratch and result are disjoint. For two or more values, provide
 * at least count scratch elements. Invalid arguments leave scratch and
 * result unchanged. A successful call stores the duplicate decision. */
static bool contains_duplicate(const int *values, size_t count,
                               int *scratch, size_t scratch_capacity,
                               bool *result)
{
    if (result == NULL || count > SIZE_MAX / sizeof(*values) ||
        (count != 0 && values == NULL)) {
        return false;
    }
    if (count < 2) {
        *result = false;
        return true;
    }
    if (scratch == NULL || scratch_capacity < count) {
        return false;
    }

    memcpy(scratch, values, count * sizeof(*values));
    qsort(scratch, count, sizeof(*scratch), compare_ints);

    for (size_t index = 1; index < count; ++index) {
        if (scratch[index - 1] == scratch[index]) {
            *result = true;
            return true;
        }
    }
    *result = false;
    return true;
}

static bool all_pairs_duplicate(const int *values, size_t count)
{
    for (size_t first = 0; first < count; ++first) {
        for (size_t second = first + 1; second < count; ++second) {
            if (values[first] == values[second]) {
                return true;
            }
        }
    }
    return false;
}

static void check_decision(const int *values, size_t count, bool expected)
{
    int snapshot[6];
    int scratch[7];
    bool result = !expected;

    assert(count <= sizeof(snapshot) / sizeof(snapshot[0]));
    memcpy(snapshot, values, count * sizeof(*values));
    scratch[count] = 19;
    assert(contains_duplicate(values, count, scratch, count + 1, &result));
    assert(result == expected);
    assert(memcmp(values, snapshot, count * sizeof(*values)) == 0);
    assert(scratch[count] == 19);
}

static void test_examples(void)
{
    const int fixture[] = {3, 1, 3};
    const int distinct[] = {INT_MAX, 0, INT_MIN, -1};
    const int repeated_extremes[] = {INT_MIN, INT_MAX, INT_MIN, INT_MAX};
    const int single = INT_MAX;
    bool result = true;

    assert(contains_duplicate(NULL, 0, NULL, 0, &result) && !result);
    result = true;
    assert(contains_duplicate(&single, 1, NULL, 0, &result) && !result);
    assert(compare_ints(&distinct[2], &distinct[0]) < 0);
    assert(compare_ints(&distinct[0], &distinct[2]) > 0);
    assert(compare_ints(&distinct[2], &repeated_extremes[0]) == 0);

    check_decision(fixture, sizeof(fixture) / sizeof(fixture[0]), true);
    check_decision(distinct, sizeof(distinct) / sizeof(distinct[0]), false);
    check_decision(repeated_extremes,
                   sizeof(repeated_extremes) / sizeof(repeated_extremes[0]), true);
}

static void check_rejection(const int *values, size_t count, size_t capacity,
                            bool use_scratch, bool use_result)
{
    int scratch[] = {1, 2, 3};
    bool result = true;

    assert(!contains_duplicate(values, count, use_scratch ? scratch : NULL,
                               capacity, use_result ? &result : NULL));
    assert(scratch[0] == 1 && scratch[1] == 2 && scratch[2] == 3);
    assert(result);
}

static void test_invalid_arguments(void)
{
    const int values[] = {2, 1, 2};

    check_rejection(values, 3, 3, true, false);
    check_rejection(NULL, 1, 0, false, true);
    check_rejection(NULL, 3, 3, true, true);
    check_rejection(values, 3, 0, false, true);
    check_rejection(values, 3, 2, true, true);
    if (sizeof(*values) > 1) {
        check_rejection(values, SIZE_MAX / sizeof(*values) + 1,
                        SIZE_MAX, true, true);
    }
}

static void test_all_pairs_oracle(void)
{
    const int alphabet[] = {INT_MIN, -1, 0, 1, INT_MAX};
    const size_t symbols = sizeof(alphabet) / sizeof(alphabet[0]);
    int values[6];

    for (size_t count = 0, cases = 1;
         count <= sizeof(values) / sizeof(values[0]);
         ++count, cases *= symbols) {
        for (size_t code = 0; code < cases; ++code) {
            size_t digits = code;
            for (size_t i = 0; i < count; ++i) {
                values[i] = alphabet[digits % symbols];
                digits /= symbols;
            }
            check_decision(values, count, all_pairs_duplicate(values, count));
        }
    }
}

int main(void)
{
    test_examples();
    test_invalid_arguments();
    test_all_pairs_oracle();
    puts("Contains Duplicate checked-sort tests passed.");
    return 0;
}

#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The two arrays are disjoint and their used prefixes are sorted.
 * A checked argument failure leaves the destination unchanged.
 */
static bool merge_sorted(int *first, size_t capacity, size_t m,
                         const int *second, size_t n)
{
    if (capacity > SIZE_MAX / sizeof(*first) || m > capacity || n > capacity - m ||
        (first == NULL && capacity != 0) || (second == NULL && n != 0)) {
        return false;
    }
    if (n == 0) {
        return true;
    }
    if (m == 0 || first[m - 1] <= second[0]) {
        memcpy(first + m, second, n * sizeof(*second));
        return true;
    }

    size_t end = m + n;
    while (n != 0) {
        if (m != 0 && first[m - 1] > second[n - 1]) {
            first[--end] = first[--m];
        } else {
            first[--end] = second[--n];
        }
    }
    return true;
}

enum { MAX_RUN = 4, RUN_COUNT = 35 };

typedef struct {
    int values[MAX_RUN];
    size_t count;
} Run;

static size_t small_runs(Run *runs)
{
    size_t count = 0;
    for (size_t negative = 0; negative <= MAX_RUN; ++negative) {
        for (size_t zero = 0; negative + zero <= MAX_RUN; ++zero) {
            for (size_t positive = 0; negative + zero + positive <= MAX_RUN; ++positive) {
                Run *run = &runs[count++];
                run->count = negative + zero + positive;
                for (size_t i = 0; i < negative; ++i) {
                    run->values[i] = -1;
                }
                for (size_t i = negative; i < negative + zero; ++i) {
                    run->values[i] = 0;
                }
                for (size_t i = negative + zero; i < run->count; ++i) {
                    run->values[i] = 1;
                }
            }
        }
    }
    return count;
}

static int compare_ints(const void *left, const void *right)
{
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

static void check_small_runs(void)
{
    Run runs[RUN_COUNT];
    const size_t count = small_runs(runs);
    assert(count == RUN_COUNT);
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = 0; j < count; ++j) {
            const Run *left = &runs[i];
            const Run *right = &runs[j];
            const size_t length = left->count + right->count;
            int guarded[2 * MAX_RUN + 2] = {0};
            int expected[2 * MAX_RUN];
            int source[MAX_RUN];
            guarded[0] = -99;
            guarded[length + 1] = 99;
            memcpy(guarded + 1, left->values, left->count * sizeof(int));
            memcpy(expected, left->values, left->count * sizeof(int));
            memcpy(source, right->values, right->count * sizeof(int));
            memcpy(expected + left->count, source, right->count * sizeof(int));
            qsort(expected, length, sizeof(int), compare_ints);

            assert(merge_sorted(guarded + 1, length, left->count, source, right->count));
            assert(guarded[0] == -99 && guarded[length + 1] == 99);
            for (size_t k = 0; k < length; ++k) {
                assert(guarded[k + 1] == expected[k]);
            }
            for (size_t k = 0; k < right->count; ++k) {
                assert(source[k] == right->values[k]);
            }
        }
    }
}

static void check_arguments(void)
{
    int first[] = {1, 2, 3};
    const int other[] = {4};
    assert(merge_sorted(NULL, 0, 0, NULL, 0));
    assert(!merge_sorted(NULL, 1, 0, other, 1));
    assert(!merge_sorted(first, 3, 1, NULL, 1));
    assert(!merge_sorted(first, 3, 4, other, 0));
    assert(!merge_sorted(first, 3, 3, other, 1));
    assert(!merge_sorted(first, 3, 1, other, SIZE_MAX));
    if (sizeof(int) > 1) {
        assert(!merge_sorted(first, SIZE_MAX, 1, other, 1));
    }
    assert(merge_sorted(first, 3, 3, NULL, 0));
    assert(first[0] == 1 && first[1] == 2 && first[2] == 3);
}

static void check_large_append(void)
{
    enum { LENGTH = 1024 };
    int first[2 * LENGTH];
    int second[LENGTH];
    for (int i = 0; i < LENGTH; ++i) {
        first[i] = i;
        second[i] = i + LENGTH;
    }
    assert(merge_sorted(first, 2 * LENGTH, LENGTH, second, LENGTH));
    for (int i = 0; i < 2 * LENGTH; ++i) {
        assert(first[i] == i);
    }
}

int main(void)
{
    int first[] = {INT_MIN, 0, 0, 0};
    const int second[] = {-1, INT_MAX};
    assert(merge_sorted(first, 4, 2, second, 2));
    assert(first[0] == INT_MIN && first[1] == -1 && first[2] == 0 && first[3] == INT_MAX);

    check_arguments();
    check_large_append();
    check_small_runs();
    puts("1225 sorted-run merge cases");
    return 0;
}

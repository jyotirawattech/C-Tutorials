#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

static bool greaterThanDouble(int left, int right) {
    if (right > INT_MAX / 2) {
        return false;
    }
    if (right < INT_MIN / 2) {
        return true;
    }
    return left > right * 2;
}

static size_t runEnd(size_t start, size_t width, size_t count) {
    size_t remaining = count - start;
    return start + (remaining < width ? remaining : width);
}

static uint64_t mergeRuns(const int *source, int *destination,
                          size_t left, size_t middle, size_t end) {
    uint64_t pairs = 0;
    size_t right = middle;
    for (size_t i = left; i < middle; ++i) {
        while (right < end && greaterThanDouble(source[i], source[right])) {
            ++right;
        }
        pairs += right - middle;
    }

    size_t a = left;
    size_t b = middle;
    for (size_t i = left; i < end; ++i) {
        if (a < middle && (b == end || source[a] <= source[b])) {
            destination[i] = source[a++];
        } else {
            destination[i] = source[b++];
        }
    }
    return pairs;
}

/* Input, used scratch arrays and result must name disjoint valid storage. */
bool countReversePairs(const int *values, size_t count, int *first, int *second,
                       size_t capacity, uint64_t *result) {
    if (result == NULL || (values == NULL && count != 0) ||
        count > UINT32_MAX || count > SIZE_MAX / sizeof *values) {
        return false;
    }
    if (count < 2) {
        *result = 0;
        return true;
    }
    if (first == NULL || second == NULL || capacity < count ||
        capacity > SIZE_MAX / sizeof *first) {
        return false;
    }

    for (size_t i = 0; i < count; ++i) {
        first[i] = values[i];
    }
    int *source = first;
    int *destination = second;
    uint64_t pairs = 0;
    for (size_t width = 1; width < count; width *= 2) {
        for (size_t start = 0; start < count;) {
            size_t middle = runEnd(start, width, count);
            size_t end = runEnd(middle, width, count);
            pairs += mergeRuns(source, destination, start, middle, end);
            start = end;
        }
        int *previous = source;
        source = destination;
        destination = previous;
        if (width >= count - width) {
            break;
        }
    }

    *result = pairs;
    return true;
}

#ifndef REVERSE_PAIRS_NO_TEST_MAIN
#include <assert.h>
#include <stdio.h>
#include <string.h>

_Static_assert(INT_MAX <= INT64_MAX / 2 && INT_MIN >= INT64_MIN / 2,
               "The widened test oracle requires int values to fit doubled in int64_t.");

static uint64_t oracle(const int *values, size_t count) {
    uint64_t result = 0;
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = i + 1; j < count; ++j) {
            result += (int64_t)values[i] > 2 * (int64_t)values[j];
        }
    }
    return result;
}

static size_t testSmallArrays(void) {
    const int alphabet[] = {INT_MIN, -1, INT_MAX};
    size_t arrangements = 1;
    size_t cases = 0;
    for (size_t n = 0; n <= 8; ++n) {
        for (size_t code = 0; code < arrangements; ++code) {
            int values[8];
            int original[8];
            int first[9];
            int second[9];
            first[n] = 31;
            second[n] = 32;
            size_t digits = code;
            for (size_t i = 0; i < n; ++i) {
                values[i] = alphabet[digits % 3];
                digits /= 3;
            }
            memcpy(original, values, n * sizeof *values);
            uint64_t result = UINT64_MAX;
            assert(countReversePairs(values, n, first, second, n + 1, &result));
            assert(result == oracle(original, n));
            assert(memcmp(values, original, n * sizeof *values) == 0);
            assert(first[n] == 31 && second[n] == 32);
            ++cases;
        }
        arrangements *= 3;
    }
    return cases;
}

static void testBoundaries(void) {
    const int values[] = {1, 3, 2, 3, 1};
    int first[5] = {91, 92, 93, 94, 95};
    int second[5] = {81, 82, 83, 84, 85};
    uint64_t result = 42;
    assert(!countReversePairs(values, 5, first, second, 4, &result));
    assert(!countReversePairs(values, 5, first, NULL, 5, &result));
    assert(!countReversePairs(NULL, 5, first, second, 5, &result));
    assert(!countReversePairs(values, 5, first, second, 5, NULL));
    if (sizeof(int) > 1) {
        size_t oversized = SIZE_MAX / sizeof(int) + 1;
        assert(!countReversePairs(values, oversized, first, second, 5, &result));
        assert(!countReversePairs(values, 5, first, second, oversized, &result));
    }
    assert(result == 42);
    for (size_t i = 0; i < 5; ++i) {
        assert(first[i] == 91 + (int)i && second[i] == 81 + (int)i);
    }
    assert(countReversePairs(NULL, 0, NULL, NULL, 0, &result) && result == 0);
    assert(countReversePairs(values, 1, NULL, NULL, 0, &result) && result == 0);
    assert(countReversePairs(values, 5, first, second, 5, &result) && result == 2);
}

static void testWideCount(void) {
    enum { COUNT = 65537 };
    static int values[COUNT];
    static int first[COUNT];
    static int second[COUNT];
    for (size_t i = 0; i < COUNT; ++i) {
        values[i] = -1;
    }
    uint64_t result;
    assert(countReversePairs(values, COUNT, first, second, COUNT, &result));
    assert(result == UINT64_C(2147516416));
}

int main(void) {
    size_t cases = testSmallArrays();
    testBoundaries();
    testWideCount();
    printf("[PASSED] Reverse Pairs: %zu pair oracle cases, guarded buffers and wide count.\n", cases);
    return 0;
}
#endif

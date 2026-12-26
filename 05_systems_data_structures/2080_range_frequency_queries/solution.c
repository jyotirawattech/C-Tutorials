#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_VALUE = 10000 };

typedef struct {
    int starts[MAX_VALUE + 2];
    int positions[];
} PackedRangeIndex;

/* The index owns its position data. Release the returned block with free(). */
static PackedRangeIndex *packed_index_create_with_allocator(
    const int *values, size_t length, void *(*allocate)(size_t)) {
    if ((length != 0 && values == NULL) || length > (size_t)INT_MAX ||
        length > (SIZE_MAX - sizeof(PackedRangeIndex)) / sizeof(int)) {
        return NULL;
    }

    PackedRangeIndex *index = allocate(sizeof(*index) + length * sizeof(int));
    if (index == NULL) {
        return NULL;
    }
    memset(index->starts, 0, sizeof(index->starts));
    for (size_t i = 0; i < length; ++i) {
        int value = values[i];
        if (value < 1 || value > MAX_VALUE) {
            free(index);
            return NULL;
        }
        ++index->starts[value];
    }

    /* Convert counts to exclusive ends. The final slot is the length sentinel. */
    for (int value = 1; value <= MAX_VALUE; ++value) {
        index->starts[value] += index->starts[value - 1];
    }
    index->starts[MAX_VALUE + 1] = (int)length;
    for (size_t i = length; i > 0; --i) {
        int value = values[i - 1];
        int slot = --index->starts[value];
        index->positions[slot] = (int)(i - 1);
    }
    return index;
}

static PackedRangeIndex *packed_index_create(const int *values, size_t length) {
    return packed_index_create_with_allocator(values, length, malloc);
}

static int lower_bound(const int *positions, int low, int high, int target) {
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (positions[mid] < target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

/* Bounds are inclusive. A return of -1 denotes an invalid query. */
static int packed_range_count(const PackedRangeIndex *index, int left, int right, int value) {
    if (index == NULL || value < 1 || value > MAX_VALUE || left < 0 ||
        right < left || right >= index->starts[MAX_VALUE + 1]) {
        return -1;
    }
    int start = index->starts[value];
    int end = index->starts[value + 1];
    int first = lower_bound(index->positions, start, end, left);
    int after_last = lower_bound(index->positions, first, end, right + 1);
    return after_last - first;
}

static size_t allocation_calls;
static size_t requested_bytes;

static void *counting_malloc(size_t bytes) {
    ++allocation_calls;
    requested_bytes = bytes;
    return malloc(bytes);
}

static void *failing_malloc(size_t bytes) {
    ++allocation_calls;
    requested_bytes = bytes;
    return NULL;
}

static void test_ownership_and_ranges(void) {
    int values[] = {1, 2, MAX_VALUE, 2, 2, MAX_VALUE};
    const int expected[] = {1, 2, MAX_VALUE, 2, 2, MAX_VALUE};
    PackedRangeIndex *index = packed_index_create(values, 6);
    assert(index != NULL);
    assert(memcmp(values, expected, sizeof(values)) == 0);
    values[0] = 2;
    assert(packed_range_count(index, 0, 5, 1) == 1);
    assert(packed_range_count(index, 0, 5, 2) == 3);
    assert(packed_range_count(index, 1, 4, MAX_VALUE) == 1);
    assert(packed_range_count(index, 2, 2, 2) == 0);
    assert(packed_range_count(index, 2, 2, MAX_VALUE) == 1);
    assert(packed_range_count(index, 0, 5, 123) == 0);
    assert(packed_range_count(index, -1, 2, 2) == -1);
    assert(packed_range_count(index, 2, 1, 2) == -1);
    assert(packed_range_count(index, 0, 6, 2) == -1);
    assert(packed_range_count(index, 0, INT_MAX, 2) == -1);
    assert(packed_range_count(index, 0, 5, 0) == -1);
    assert(packed_range_count(index, 0, 5, MAX_VALUE + 1) == -1);
    free(index);
}

static void test_creation_errors(void) {
    PackedRangeIndex *empty = packed_index_create(NULL, 0);
    assert(empty != NULL);
    assert(packed_range_count(empty, 0, 0, 1) == -1);
    assert(packed_range_count(NULL, 0, 0, 1) == -1);
    free(empty);

    const int too_low[] = {1, 0};
    const int too_high[] = {1, MAX_VALUE + 1};
    assert(packed_index_create(NULL, 1) == NULL);
    assert(packed_index_create(too_low, 2) == NULL);
    assert(packed_index_create(too_high, 2) == NULL);
    if ((uintmax_t)SIZE_MAX > (uintmax_t)INT_MAX) {
        assert(packed_index_create(too_low, (size_t)INT_MAX + 1U) == NULL);
    }
    assert(packed_index_create(too_low, SIZE_MAX) == NULL);

    allocation_calls = 0;
    assert(packed_index_create_with_allocator(too_low, 1, failing_malloc) == NULL);
    assert(allocation_calls == 1);
    assert(requested_bytes == sizeof(PackedRangeIndex) + sizeof(int));
}

static void test_full_value_domain(void) {
    int *values = malloc(MAX_VALUE * sizeof(*values));
    assert(values != NULL);
    for (int i = 0; i < MAX_VALUE; ++i) {
        values[i] = MAX_VALUE - i;
    }
    allocation_calls = 0;
    PackedRangeIndex *index = packed_index_create_with_allocator(values, MAX_VALUE, counting_malloc);
    assert(index != NULL);
    assert(allocation_calls == 1);
    assert(requested_bytes == sizeof(*index) + MAX_VALUE * sizeof(int));
    for (int value = 1; value <= MAX_VALUE; ++value) {
        int position = MAX_VALUE - value;
        assert(packed_range_count(index, position, position, value) == 1);
        assert(packed_range_count(index, 0, MAX_VALUE - 1, value) == 1);
    }
    free(index);
    free(values);
}

static void test_exhaustive_small_inputs(void) {
    const int alphabet[] = {1, 2, MAX_VALUE};
    const int queries[] = {1, 2, 3, MAX_VALUE};
    int values[6];
    int cases = 1;
    size_t comparisons = 0;
    for (int length = 1; length <= 6; ++length) {
        cases *= 3;
        for (int encoding = 0; encoding < cases; ++encoding) {
            int digits = encoding;
            for (int i = 0; i < length; ++i) {
                values[i] = alphabet[digits % 3];
                digits /= 3;
            }
            PackedRangeIndex *index = packed_index_create(values, (size_t)length);
            assert(index != NULL);
            for (int left = 0; left < length; ++left) {
                for (int right = left; right < length; ++right) {
                    for (size_t v = 0; v < sizeof(queries) / sizeof(queries[0]); ++v) {
                        int expected = 0;
                        for (int i = left; i <= right; ++i) {
                            expected += values[i] == queries[v];
                        }
                        assert(packed_range_count(index, left, right, queries[v]) == expected);
                        ++comparisons;
                    }
                }
            }
            free(index);
        }
    }
    assert(comparisons == 79824);
}

int main(void) {
    test_ownership_and_ranges();
    test_creation_errors();
    test_full_value_domain();
    test_exhaustive_small_inputs();
    puts("Range frequency packed index tests passed.");
    return 0;
}

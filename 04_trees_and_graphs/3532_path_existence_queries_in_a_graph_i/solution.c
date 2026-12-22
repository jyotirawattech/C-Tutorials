#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t length;
    size_t boundary_count;
    int *boundaries;
} GapIndex;

/* low <= high. Compare across zero without forming a signed difference. */
static bool starts_component(int low, int high, uintmax_t max_gap)
{
    if (low < 0 && high >= 0) {
        const uintmax_t distance_to_minus_one = (uintmax_t)(-(low + 1));
        if (distance_to_minus_one >= max_gap) {
            return true;
        }
        return (uintmax_t)high > max_gap - distance_to_minus_one - 1;
    }
    return (uintmax_t)(high - low) > max_gap;
}

void gap_index_destroy(GapIndex *index)
{
    if (index != NULL) {
        free(index->boundaries);
        *index = (GapIndex){0};
    }
}

static bool gap_index_build_with_allocator(const int *values, size_t length,
                                           uintmax_t max_gap, GapIndex *out,
                                           void *(*allocate)(size_t))
{
    if (out == NULL || (uintmax_t)length > (uintmax_t)INT_MAX ||
        (length > 0 && values == NULL)) {
        return false;
    }
    size_t count = 0;
    for (size_t i = 1; i < length; ++i) {
        if (values[i] < values[i - 1]) {
            return false;
        }
        count += starts_component(values[i - 1], values[i], max_gap);
    }

    int *boundaries = NULL;
    if (count != 0) {
        if (count > SIZE_MAX / sizeof(*boundaries)) {
            return false;
        }
        boundaries = allocate(count * sizeof(*boundaries));
        if (boundaries == NULL) {
            return false;
        }
        size_t written = 0;
        for (size_t i = 1; i < length; ++i) {
            if (starts_component(values[i - 1], values[i], max_gap)) {
                boundaries[written++] = (int)i;
            }
        }
    }

    gap_index_destroy(out);
    *out = (GapIndex){
        .length = length,
        .boundary_count = count,
        .boundaries = boundaries,
    };
    return true;
}

/* out is zero-initialized or owns an existing index and is separate from values.
 * values is read only during the build. Failure preserves the existing index.
 */
bool gap_index_build(const int *values, size_t length, uintmax_t max_gap, GapIndex *out)
{
    return gap_index_build_with_allocator(values, length, max_gap, out, malloc);
}

/* A false return reports an invalid request and leaves connected untouched. */
bool gap_index_query(const GapIndex *index, size_t first, size_t second,
                     bool *connected)
{
    if (index == NULL || connected == NULL ||
        first >= index->length || second >= index->length) {
        return false;
    }
    const size_t low_endpoint = first < second ? first : second;
    const size_t high_endpoint = first < second ? second : first;
    size_t low = 0;
    size_t high = index->boundary_count;
    while (low < high) {
        const size_t middle = low + (high - low) / 2;
        if ((size_t)index->boundaries[middle] <= low_endpoint) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }

    *connected = low == index->boundary_count ||
                 (size_t)index->boundaries[low] > high_endpoint;
    return true;
}

enum { ORACLE_MAX_LENGTH = 6 };

/* Build neighbors from every pair. The oracle fixtures use values -2 to 2. */
static bool connected_by_traversal(const int *values, size_t length, int max_gap,
                                   size_t first, size_t second)
{
    bool visited[ORACLE_MAX_LENGTH] = {false};
    size_t queue[ORACLE_MAX_LENGTH];
    size_t end = 0;
    queue[end++] = first;
    visited[first] = true;
    for (size_t head = 0; head < end; ++head) {
        const size_t u = queue[head];
        if (u == second) {
            return true;
        }
        for (size_t v = 0; v < length; ++v) {
            const int difference = values[u] - values[v];
            if (!visited[v] && difference >= -max_gap && difference <= max_gap) {
                visited[v] = true;
                queue[end++] = v;
            }
        }
    }
    return false;
}

static size_t check_sorted_arrays(int *values, size_t length, size_t position)
{
    if (position < length) {
        size_t checks = 0;
        const int start = position == 0 ? -2 : values[position - 1];
        for (int value = start; value <= 2; ++value) {
            values[position] = value;
            checks += check_sorted_arrays(values, length, position + 1);
        }
        return checks;
    }

    int original[ORACLE_MAX_LENGTH];
    memcpy(original, values, length * sizeof(*values));
    GapIndex index = {0};
    for (int max_gap = 0; max_gap <= 4; ++max_gap) {
        assert(gap_index_build(values, length, (uintmax_t)max_gap, &index));
        assert(memcmp(original, values, length * sizeof(*values)) == 0);
        assert(index.length == length);
        for (size_t first = 0; first < length; ++first) {
            for (size_t second = 0; second < length; ++second) {
                bool connected = false;
                assert(gap_index_query(&index, first, second, &connected));
                assert(connected == connected_by_traversal(values, length,
                                                           max_gap, first, second));
            }
        }
    }
    gap_index_destroy(&index);
    return 5 * length * length;
}

static size_t allocation_calls;
static size_t last_request;

static void *decline_allocation(size_t bytes)
{
    ++allocation_calls;
    last_request = bytes;
    return NULL;
}

static void *record_allocation(size_t bytes)
{
    ++allocation_calls;
    last_request = bytes;
    return malloc(bytes);
}

static void check_index_lifecycle(void)
{
    const int values[] = {-3, -1, -1, 1, 7, 8, 30};
    const size_t length = sizeof(values) / sizeof(*values);
    GapIndex index = {0};
    bool connected;
    assert(gap_index_build(values, length, 2, &index));
    assert(index.boundary_count == 2);
    assert(index.boundaries[0] == 4 && index.boundaries[1] == 6);
    assert(gap_index_query(&index, 0, 3, &connected) && connected);
    assert(gap_index_query(&index, 0, 4, &connected) && !connected);
    assert(gap_index_query(&index, 5, 4, &connected) && connected);
    assert(gap_index_query(&index, 6, 6, &connected) && connected);
    assert(!gap_index_query(&index, 0, length, &connected) && connected);
    assert(!gap_index_query(&index, length, 0, &connected) && connected);
    assert(!gap_index_query(&index, 0, 0, NULL));
    assert(!gap_index_query(NULL, 0, 0, &connected));

    int *const original_boundaries = index.boundaries;
    const int descending[] = {0, 5, -3};
    assert(!gap_index_build(descending, 3, 2, &index));
    assert(!gap_index_build(NULL, 1, 2, &index));
    assert(!gap_index_build(values, length, 2, NULL));
    if ((uintmax_t)SIZE_MAX > (uintmax_t)INT_MAX) {
        assert(!gap_index_build(values, (size_t)INT_MAX + 1, 2, &index));
    }
    allocation_calls = 0;
    assert(!gap_index_build_with_allocator(values, length, 2, &index,
                                           decline_allocation));
    assert(allocation_calls == 1 && last_request == 2 * sizeof(int));
    assert(index.boundaries == original_boundaries);
    assert(index.length == length && index.boundary_count == 2);
    assert(gap_index_query(&index, 5, 6, &connected) && !connected);

    allocation_calls = 0;
    assert(gap_index_build_with_allocator(values, length, 29, &index,
                                          decline_allocation));
    assert(index.boundaries == NULL && index.boundary_count == 0);
    assert(allocation_calls == 0);
    assert(gap_index_query(&index, 0, 6, &connected) && connected);
    assert(gap_index_build_with_allocator(NULL, 0, 0, &index, decline_allocation));
    assert(index.length == 0 && allocation_calls == 0);
    assert(!gap_index_query(&index, 0, 0, &connected) && connected);
    gap_index_destroy(&index);
    gap_index_destroy(&index);
    gap_index_destroy(NULL);
}

static void check_integer_limits(void)
{
    const int chain[] = {INT_MIN, -1, 0, INT_MAX};
    const int extremes[] = {INT_MIN, INT_MAX};
    GapIndex index = {0};
    bool connected;
    assert(gap_index_build(chain, 4, (uintmax_t)INT_MAX, &index));
    assert(gap_index_query(&index, 0, 3, &connected) && connected);
    assert(gap_index_build(extremes, 2, (uintmax_t)INT_MAX, &index));
    assert(gap_index_query(&index, 0, 1, &connected) && !connected);

    const uintmax_t distance_to_minus_one = (uintmax_t)(-(INT_MIN + 1));
    if (distance_to_minus_one < UINTMAX_MAX - (uintmax_t)INT_MAX) {
        const uintmax_t full_gap = distance_to_minus_one + (uintmax_t)INT_MAX + 1;
        assert(gap_index_build(extremes, 2, full_gap - 1, &index));
        assert(gap_index_query(&index, 1, 0, &connected) && !connected);
        assert(gap_index_build(extremes, 2, full_gap, &index));
        assert(gap_index_query(&index, 1, 0, &connected) && connected);
    }
    gap_index_destroy(&index);
}

static void check_sample_storage(void)
{
    if ((uintmax_t)INT_MAX < 100000 || SIZE_MAX / sizeof(int) < 100000) {
        return;
    }
    const size_t length = (size_t)100000;
    int *values = malloc(length * sizeof(*values));
    assert(values != NULL);
    for (size_t i = 0; i < length; ++i) {
        values[i] = 2 * (int)(i / 20000);
    }
    GapIndex index = {0};
    allocation_calls = 0;
    assert(gap_index_build_with_allocator(values, length, 1, &index,
                                          record_allocation));
    assert(allocation_calls == 1 && last_request == 4 * sizeof(int));
    assert(index.boundary_count == 4);
    for (size_t i = 0; i < index.boundary_count; ++i) {
        assert(index.boundaries[i] == (int)((i + 1) * 20000));
    }
    free(values);
    bool connected;
    assert(gap_index_query(&index, 20000, 39999, &connected) && connected);
    assert(gap_index_query(&index, 20000, 40000, &connected) && !connected);
    gap_index_destroy(&index);
}

int main(void)
{
    check_index_lifecycle();
    check_integer_limits();
    check_sample_storage();
    size_t checks = 0;
    int values[ORACLE_MAX_LENGTH];
    for (size_t length = 1; length <= ORACLE_MAX_LENGTH; ++length) {
        checks += check_sorted_arrays(values, length, 0);
    }
    assert(checks == 61050);
    printf("Gap boundary tests passed: %zu exhaustive graph queries and allocation checks\n",
           checks);
    return 0;
}

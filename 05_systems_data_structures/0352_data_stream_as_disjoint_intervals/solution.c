#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { MAX_VALUE = 10000 };

typedef struct {
    int first;
    int last;
} Interval;

typedef struct {
    Interval *items;
    size_t count;
    size_t capacity;
} RangeSummary;

static bool valid_storage(const RangeSummary *summary) {
    return summary != NULL && summary->count <= summary->capacity &&
           summary->capacity <= SIZE_MAX / sizeof(Interval) &&
           (summary->items != NULL || summary->capacity == 0);
}

/* Initialize with {items, 0, capacity}. The caller owns the array and keeps it
 * disjoint from the summary and snapshot arguments. The routines maintain
 * sorted, nonadjacent runs and trust that invariant on later calls. */
static bool ranges_add(RangeSummary *summary, int value) {
    if (!valid_storage(summary) || value < 0 || value > MAX_VALUE) {
        return false;
    }

    Interval *items = summary->items;
    size_t lo = 0;
    size_t hi = summary->count;
    // Find the first run starting strictly after value.
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (items[mid].first <= value) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    size_t pos = lo;
    if (pos > 0 && value <= items[pos - 1].last) {
        return true;
    }

    bool joins_left = pos > 0 && items[pos - 1].last + 1 == value;
    bool joins_right = pos < summary->count && items[pos].first == value + 1;
    if (joins_left && joins_right) {
        items[pos - 1].last = items[pos].last;
        memmove(items + pos, items + pos + 1,
                (summary->count - pos - 1) * sizeof(*items));
        --summary->count;
    } else if (joins_left) {
        items[pos - 1].last = value;
    } else if (joins_right) {
        items[pos].first = value;
    } else {
        if (summary->count == summary->capacity) {
            return false;
        }
        memmove(items + pos + 1, items + pos,
                (summary->count - pos) * sizeof(*items));
        items[pos] = (Interval){value, value};
        ++summary->count;
    }
    return true;
}

/* Copy into nonoverlapping caller storage. A failed call changes neither out
 * nor written. An empty summary needs no output buffer. */
static bool ranges_snapshot(const RangeSummary *summary, Interval *out,
                            size_t capacity, size_t *written) {
    if (!valid_storage(summary) || written == NULL || capacity < summary->count ||
        (summary->count != 0 && out == NULL)) {
        return false;
    }
    if (summary->count != 0) {
        memcpy(out, summary->items, summary->count * sizeof(*out));
    }
    *written = summary->count;
    return true;
}

static void check_interval(Interval actual, int first, int last) {
    assert(actual.first == first && actual.last == last);
}

static void test_merges_and_snapshot(void) {
    Interval items[4];
    RangeSummary summary = {items, 0, 4};
    assert(ranges_add(&summary, 8));
    assert(ranges_add(&summary, 4));
    assert(ranges_add(&summary, 0));
    assert(ranges_add(&summary, 2));
    assert(summary.count == 4);

    // A full buffer can still accept duplicates, extensions and bridges.
    assert(ranges_add(&summary, 4));
    assert(ranges_add(&summary, 7));
    assert(ranges_add(&summary, 9));
    assert(summary.count == 4);
    assert(ranges_add(&summary, 1));
    assert(summary.count == 3);
    check_interval(items[0], 0, 2);
    check_interval(items[1], 4, 4);
    check_interval(items[2], 7, 9);

    Interval out[4] = {{-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}};
    size_t written = 99;
    assert(ranges_snapshot(&summary, out, 4, &written) && written == 3);
    check_interval(out[0], 0, 2);
    check_interval(out[1], 4, 4);
    check_interval(out[2], 7, 9);
    check_interval(out[3], -1, -1);
    assert(ranges_add(&summary, 3) && summary.count == 2);
    check_interval(items[0], 0, 4);
    check_interval(out[0], 0, 2);
}

static void test_rejected_operations(void) {
    Interval items[2] = {{-1, -1}, {-1, -1}};
    RangeSummary summary = {items, 0, 2};
    Interval out[2] = {{-2, -2}, {-3, -3}};
    size_t written = 99;
    assert(ranges_snapshot(&summary, NULL, 0, &written) && written == 0);
    assert(ranges_add(&summary, 2));
    assert(ranges_add(&summary, 6));
    assert(!ranges_add(&summary, 4));
    assert(!ranges_add(&summary, -1));
    assert(!ranges_add(&summary, MAX_VALUE + 1));
    assert(summary.count == 2);
    check_interval(items[0], 2, 2);
    check_interval(items[1], 6, 6);

    written = 99;
    assert(!ranges_snapshot(&summary, out, 1, &written));
    assert(!ranges_snapshot(&summary, NULL, 2, &written));
    assert(!ranges_snapshot(&summary, out, 2, NULL));
    assert(!ranges_snapshot(NULL, out, 2, &written));
    assert(written == 99);
    check_interval(out[0], -2, -2);
    check_interval(out[1], -3, -3);

    RangeSummary no_space = {NULL, 0, 0};
    assert(!ranges_add(&no_space, 0));
    assert(ranges_snapshot(&no_space, NULL, 0, &written) && written == 0);
    assert(!ranges_add(NULL, 0));
    RangeSummary missing_backing = {NULL, 0, 1};
    assert(!ranges_add(&missing_backing, 0));
    RangeSummary bad_count = {items, 2, 1};
    assert(!ranges_add(&bad_count, 6));
    assert(!ranges_snapshot(&bad_count, out, 2, &written));
    RangeSummary bad_capacity = {items, 0, SIZE_MAX};
    assert(!ranges_add(&bad_capacity, 6));
}

static void test_exhaustive_small_streams(void) {
    enum { ALPHABET = 5, STEPS = 6, SEQUENCES = 15625 };
    for (int sequence = 0; sequence < SEQUENCES; ++sequence) {
        bool seen[ALPHABET] = {false};
        Interval items[ALPHABET];
        RangeSummary summary = {items, 0, ALPHABET};
        int code = sequence;
        for (int step = 0; step < STEPS; ++step) {
            int value = code % ALPHABET;
            code /= ALPHABET;
            seen[value] = true;
            assert(ranges_add(&summary, value));

            Interval out[ALPHABET];
            size_t count = 0;
            assert(ranges_snapshot(&summary, out, ALPHABET, &count));
            size_t run = 0;
            int i = 0;
            while (i < ALPHABET) {
                if (!seen[i]) {
                    ++i;
                    continue;
                }
                int first = i;
                do {
                    ++i;
                } while (i < ALPHABET && seen[i]);
                assert(run < count);
                check_interval(out[run++], first, i - 1);
            }
            assert(run == count);
        }
    }
}

static void test_full_domain(void) {
    Interval items[MAX_VALUE / 2 + 1];
    RangeSummary summary = {items, 0, MAX_VALUE / 2 + 1};
    for (int value = MAX_VALUE; value >= 0; value -= 2) {
        assert(ranges_add(&summary, value));
    }
    assert(summary.count == MAX_VALUE / 2 + 1);
    for (size_t i = 0; i < summary.count; ++i) {
        int value = 2 * (int)i;
        check_interval(items[i], value, value);
    }
    for (int value = 1; value < MAX_VALUE; value += 2) {
        assert(ranges_add(&summary, value));
    }
    assert(summary.count == 1);
    Interval out;
    size_t written = 0;
    assert(ranges_snapshot(&summary, &out, 1, &written) && written == 1);
    check_interval(out, 0, MAX_VALUE);
}

int main(void) {
    test_merges_and_snapshot();
    test_rejected_operations();
    test_exhaustive_small_streams();
    test_full_domain();
    puts("Sorted interval stream tests passed.");
    return 0;
}

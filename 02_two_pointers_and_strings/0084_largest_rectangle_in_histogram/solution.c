#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct HistogramEntry {
    uint64_t height;
    size_t start;
};

enum HistogramStatus {
    HISTOGRAM_OK,
    HISTOGRAM_INVALID,
    HISTOGRAM_NEED_WORKSPACE,
    HISTOGRAM_OVERFLOW
};

/* Buffers and output must designate valid, disjoint objects. Scratch can
 * change on error. The area is written only after a successful scan. */
enum HistogramStatus largest_rectangle(const uint64_t *heights, size_t count,
                                       struct HistogramEntry *scratch,
                                       size_t capacity, uint64_t *area)
{
    if (area == NULL || (count != 0 && heights == NULL) ||
        (capacity != 0 && scratch == NULL)) {
        return HISTOGRAM_INVALID;
    }

    size_t used = 0;
    uint64_t best = 0;
    for (size_t right = 0;; ++right) {
        uint64_t height = right == count ? 0 : heights[right];
        size_t start = right;
        while (used != 0 && scratch[used - 1].height > height) {
            struct HistogramEntry entry = scratch[--used];
            start = entry.start;
            size_t width = right - start;
            if (entry.height > UINT64_MAX / width) {
                return HISTOGRAM_OVERFLOW;
            }
            uint64_t candidate = entry.height * (uint64_t)width;
            if (candidate > best) {
                best = candidate;
            }
        }

        if (right == count) {
            break;
        }
        if (height == 0 || (used != 0 && scratch[used - 1].height == height)) {
            continue;
        }
        if (used == capacity) {
            return HISTOGRAM_NEED_WORKSPACE;
        }
        scratch[used++] = (struct HistogramEntry){.height = height, .start = start};
    }

    *area = best;
    return HISTOGRAM_OK;
}

static uint64_t small_histogram_oracle(const uint64_t *heights, size_t count)
{
    uint64_t best = 0;
    for (size_t left = 0; left < count; ++left) {
        uint64_t shortest = UINT64_MAX;
        for (size_t right = left; right < count; ++right) {
            if (heights[right] < shortest) {
                shortest = heights[right];
            }
            uint64_t area = shortest * (right - left + 1);
            if (area > best) {
                best = area;
            }
        }
    }
    return best;
}

static size_t check_small_histograms(void)
{
    uint64_t heights[7] = {0};
    struct HistogramEntry scratch[7];
    size_t cases = 0;
    size_t combinations = 1;
    for (size_t count = 0; count <= 7; ++count) {
        for (size_t encoding = 0; encoding < combinations; ++encoding) {
            size_t digits = encoding;
            for (size_t i = 0; i < count; ++i) {
                heights[i] = digits % 4;
                digits /= 4;
            }
            uint64_t area = UINT64_MAX;
            assert(largest_rectangle(heights, count, scratch, 7, &area) ==
                   HISTOGRAM_OK);
            assert(area == small_histogram_oracle(heights, count));
            ++cases;
        }
        combinations *= 4;
    }
    return cases;
}

int main(void)
{
    struct HistogramEntry scratch[6];
    uint64_t area = UINT64_MAX;
    const uint64_t example[] = {2, 1, 5, 6, 2, 3};
    assert(largest_rectangle(example, 6, scratch, 6, &area) == HISTOGRAM_OK &&
           area == 10);

    uint64_t plateau[10000];
    for (size_t i = 0; i < 10000; ++i) {
        plateau[i] = 3;
    }
    assert(largest_rectangle(plateau, 10000, scratch, 1, &area) ==
           HISTOGRAM_OK && area == 30000);
    assert(scratch[0].height == 3 && scratch[0].start == 0);
    for (size_t i = 0; i < 10000; ++i) {
        assert(plateau[i] == 3);
    }

    assert(largest_rectangle(NULL, 0, NULL, 0, &area) == HISTOGRAM_OK &&
           area == 0);
    const uint64_t zeros[] = {0, 0, 0};
    assert(largest_rectangle(zeros, 3, NULL, 0, &area) == HISTOGRAM_OK &&
           area == 0);

    const uint64_t rising[] = {1, 2, 3, 4};
    scratch[3] = (struct HistogramEntry){.height = 17, .start = 99};
    area = 123;
    assert(largest_rectangle(rising, 4, scratch, 3, &area) ==
           HISTOGRAM_NEED_WORKSPACE && area == 123);
    assert(scratch[3].height == 17 && scratch[3].start == 99);
    assert(largest_rectangle(rising, 4, NULL, 0, &area) ==
           HISTOGRAM_NEED_WORKSPACE && area == 123);
    assert(largest_rectangle(rising, 4, scratch, 4, &area) == HISTOGRAM_OK &&
           area == 6);

    const uint64_t wide[] = {UINT64_MAX / 2, UINT64_MAX / 2};
    assert(largest_rectangle(wide, 2, scratch, 1, &area) == HISTOGRAM_OK &&
           area == UINT64_MAX - 1);
    const uint64_t maximum[] = {UINT64_MAX};
    assert(largest_rectangle(maximum, 1, scratch, 1, &area) == HISTOGRAM_OK &&
           area == UINT64_MAX);
    const uint64_t overflow[] = {UINT64_MAX / 2 + 1, UINT64_MAX / 2 + 1};
    area = 123;
    assert(largest_rectangle(overflow, 2, scratch, 1, &area) ==
           HISTOGRAM_OVERFLOW && area == 123);
    assert(largest_rectangle(NULL, 1, scratch, 6, &area) ==
           HISTOGRAM_INVALID && area == 123);
    assert(largest_rectangle(example, 6, NULL, 1, &area) ==
           HISTOGRAM_INVALID && area == 123);
    assert(largest_rectangle(example, 6, scratch, 6, NULL) ==
           HISTOGRAM_INVALID);

    printf("%zu histogram oracle cases\n", check_small_histograms());
    return 0;
}

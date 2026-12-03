#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct RankPair {
    int value;
    size_t index;
};

static void sift_down(struct RankPair *pairs, size_t root, size_t count)
{
    struct RankPair entry = pairs[root];
    while (root < count / 2) {
        size_t child = 2 * root + 1;
        size_t right = child + 1;
        if (right < count && pairs[right].value > pairs[child].value) {
            child = right;
        }
        if (entry.value >= pairs[child].value) {
            break;
        }
        pairs[root] = pairs[child];
        root = child;
    }
    pairs[root] = entry;
}

/* The caller supplies disjoint buffers of the declared extents. */
bool count_smaller(const int *values, size_t count,
                   struct RankPair *scratch, size_t scratch_capacity,
                   size_t *out, size_t output_capacity)
{
    if (count == 0) {
        return true;
    }
    if (values == NULL || scratch == NULL || out == NULL ||
        count > scratch_capacity || count > output_capacity ||
        count > SIZE_MAX / sizeof *values ||
        count > SIZE_MAX / sizeof *scratch || count > SIZE_MAX / sizeof *out) {
        return false;
    }

    for (size_t i = 0; i < count; ++i) {
        scratch[i] = (struct RankPair){.value = values[i], .index = i};
    }
    for (size_t start = count / 2; start != 0; --start) {
        sift_down(scratch, start - 1, count);
    }
    for (size_t end = count; end > 1; --end) {
        struct RankPair maximum = scratch[0];
        scratch[0] = scratch[end - 1];
        scratch[end - 1] = maximum;
        sift_down(scratch, 0, end - 1);
    }

    size_t first = 0;
    for (size_t i = 0; i < count; ++i) {
        if (i != 0 && scratch[i].value != scratch[i - 1].value) {
            first = i;
        }
        out[scratch[i].index] = first;
    }
    return true;
}

static size_t quadratic_count(const int *values, size_t count, int key)
{
    size_t smaller = 0;
    for (size_t i = 0; i < count; ++i) {
        smaller += values[i] < key;
    }
    return smaller;
}

static size_t check_short_arrays(void)
{
    enum { limit = 8 };
    const int alphabet[] = {INT_MIN, 0, INT_MAX};
    int values[limit];
    struct RankPair scratch[limit];
    size_t out[limit];
    size_t cases = 0;
    size_t combinations = 1;
    for (size_t count = 0; count <= limit; ++count) {
        for (size_t encoding = 0; encoding < combinations; ++encoding) {
            size_t digits = encoding;
            for (size_t i = 0; i < count; ++i) {
                values[i] = alphabet[digits % 3];
                digits /= 3;
            }
            assert(count_smaller(values, count, scratch, limit, out, limit));
            for (size_t i = 0; i < count; ++i) {
                assert(out[i] == quadratic_count(values, count, values[i]));
            }
            ++cases;
        }
        combinations *= 3;
    }
    return cases;
}

int main(void)
{
    const int values[] = {8, 1, 2, 2, 3};
    struct RankPair scratch[6];
    size_t out[6] = {0, 0, 0, 0, 0, 99};
    scratch[5] = (struct RankPair){.value = -1, .index = 99};
    assert(count_smaller(values, 5, scratch, 5, out, 5));
    assert(out[0] == 4 && out[1] == 0 && out[2] == 1 && out[3] == 1 &&
           out[4] == 3 && out[5] == 99);
    assert(scratch[5].value == -1 && scratch[5].index == 99);

    const int one = INT_MIN;
    struct RankPair guard = {.value = 7, .index = 11};
    size_t saved = 99;
    assert(count_smaller(NULL, 0, NULL, 0, NULL, 0));
    assert(!count_smaller(&one, 1, &guard, 0, &saved, 1));
    assert(!count_smaller(&one, 1, &guard, 1, &saved, 0));
    assert(!count_smaller(NULL, 1, &guard, 1, &saved, 1));
    assert(!count_smaller(&one, 1, NULL, 1, &saved, 1));
    assert(!count_smaller(&one, 1, &guard, 1, NULL, 1));
    assert(!count_smaller(&one, SIZE_MAX, &guard, SIZE_MAX, &saved, SIZE_MAX));
    assert(guard.value == 7 && guard.index == 11 && saved == 99);

    printf("%zu smaller-count oracle cases\n", check_short_arrays());
    return 0;
}

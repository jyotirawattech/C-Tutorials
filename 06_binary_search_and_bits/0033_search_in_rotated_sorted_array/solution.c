#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct RotatedView {
    const int *values;
    size_t count;
    size_t pivot;
};

/* The input span and view storage must be disjoint. */
bool rotated_view_init(struct RotatedView *view, const int *values, size_t count)
{
    if (view == NULL || (count != 0 && values == NULL) ||
        count > SIZE_MAX / sizeof *values) {
        return false;
    }

    size_t pivot = 0;
    for (size_t i = 1; i < count; ++i) {
        if (values[i - 1] < values[i]) {
            continue;
        }
        if (pivot != 0 || values[i - 1] == values[i]) {
            return false;
        }
        pivot = i;
    }
    if (pivot != 0 && values[count - 1] >= values[0]) {
        return false;
    }

    *view = (struct RotatedView){.values = values, .count = count, .pivot = pivot};
    return true;
}

/* Use a successfully initialized view whose input remains alive and unchanged.
 * Output storage must be separate from the view and its input span. */
bool rotated_view_find(const struct RotatedView *view, int target, size_t *index)
{
    if (view == NULL || index == NULL || view->count == 0) {
        return false;
    }

    const int *values = view->values;
    size_t first = 0;
    size_t end = view->count;
    if (view->pivot != 0) {
        if (target >= values[0]) {
            end = view->pivot;
        } else {
            first = view->pivot;
        }
    }

    size_t last = end;
    while (first < last) {
        size_t mid = first + (last - first) / 2;
        if (values[mid] < target) {
            first = mid + 1;
        } else {
            last = mid;
        }
    }
    if (first == end || values[first] != target) {
        return false;
    }

    *index = first;
    return true;
}

static size_t linear_index(const int *values, size_t count, int target)
{
    for (size_t i = 0; i < count; ++i) {
        if (values[i] == target) {
            return i;
        }
    }
    return SIZE_MAX;
}

static size_t check_rotations(void)
{
    enum { limit = 32 };
    int values[limit];
    size_t queries = 0;
    for (size_t count = 1; count <= limit; ++count) {
        int size = (int)count;
        for (size_t shift = 0; shift < count; ++shift) {
            for (size_t i = 0; i < count; ++i) {
                values[i] = 2 * (int)((i + shift) % count) - size;
            }
            struct RotatedView view;
            assert(rotated_view_init(&view, values, count));
            for (int target = -size - 1; target <= size + 1; ++target) {
                size_t expected = linear_index(values, count, target);
                size_t actual = SIZE_MAX;
                assert(rotated_view_find(&view, target, &actual) ==
                       (expected != SIZE_MAX));
                assert(actual == expected);
                ++queries;
            }
        }
    }
    return queries;
}

int main(void)
{
    const int values[] = {0, 8, INT_MAX, INT_MIN, -5};
    struct RotatedView view;
    size_t index = SIZE_MAX;
    assert(rotated_view_init(&view, values, 5));
    assert(view.pivot == 3);
    assert(rotated_view_find(&view, INT_MIN, &index) && index == 3);
    assert(rotated_view_find(&view, INT_MAX, &index) && index == 2);

    const int duplicate[] = {3, 4, 4, 1, 2};
    const int two_drops[] = {5, 3, 1};
    const int overlap[] = {3, 5, 2, 4};
    const int tied_ends[] = {3, 5, 2, 3};
    assert(!rotated_view_init(&view, duplicate, 5));
    assert(!rotated_view_init(&view, two_drops, 3));
    assert(!rotated_view_init(&view, overlap, 4));
    assert(!rotated_view_init(&view, tied_ends, 4));
    assert(!rotated_view_init(&view, NULL, 1));
    assert(!rotated_view_init(&view, values, SIZE_MAX));
    assert(!rotated_view_init(NULL, values, 5));
    assert(view.values == values && view.count == 5 && view.pivot == 3);
    assert(!rotated_view_find(&view, 3, &index) && index == 2);
    assert(!rotated_view_find(NULL, 0, &index) && index == 2);
    assert(!rotated_view_find(&view, 0, NULL));
    assert(rotated_view_init(&view, NULL, 0));
    assert(!rotated_view_find(&view, 0, &index) && index == 2);

    printf("%zu rotated-search oracle queries\n", check_rotations());
    return 0;
}

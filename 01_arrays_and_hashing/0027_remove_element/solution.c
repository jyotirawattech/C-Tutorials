#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>

/* values holds count writable int elements. A zero-length span may be NULL. */
size_t remove_unordered(int *values, size_t count, int target)
{
    size_t left = 0;
    size_t right = count;

    while (left < right) {
        if (values[left] != target) {
            ++left;
            continue;
        }

        do {
            --right;
        } while (left < right && values[right] == target);

        if (left < right) {
            values[left] = values[right];
            ++left;
        }
    }

    return right;
}

static void check_short_arrays(void)
{
    enum { MAX_COUNT = 8 };
    size_t cases = 0;

    for (size_t count = 0, patterns = 1; count <= MAX_COUNT; ++count, patterns *= 3) {
        for (size_t pattern = 0; pattern < patterns; ++pattern) {
            for (int target = -1; target <= 2; ++target) {
                int guarded[MAX_COUNT + 2] = {0};
                size_t expected[3] = {0};
                size_t actual[3] = {0};
                size_t digits = pattern;
                size_t retained = 0;
                int *values = &guarded[1];
                guarded[0] = INT_MIN;
                values[count] = INT_MAX;

                for (size_t index = 0; index < count; ++index) {
                    int value = (int)(digits % 3) - 1;
                    digits /= 3;
                    values[index] = value;
                    if (value != target) {
                        ++expected[value + 1];
                        ++retained;
                    }
                }
                size_t size = remove_unordered(values, count, target);
                assert(size == retained);
                assert(guarded[0] == INT_MIN && values[count] == INT_MAX);
                for (size_t index = 0; index < size; ++index) {
                    assert(values[index] >= -1 && values[index] <= 1);
                    ++actual[values[index] + 1];
                }
                for (size_t digit = 0; digit < 3; ++digit) {
                    assert(actual[digit] == expected[digit]);
                }
                ++cases;
            }
        }
    }

    assert(cases == 39364);
    printf("%zu unordered-removal oracle cases\n", cases);
}

int main(void)
{
    assert(remove_unordered(NULL, 0, INT_MIN) == 0);
    int limits[] = {INT_MIN, 0, INT_MAX, 0, INT_MIN};
    assert(remove_unordered(limits, sizeof limits / sizeof limits[0], 0) == 3);
    assert(limits[0] == INT_MIN && limits[1] == INT_MIN && limits[2] == INT_MAX);
    check_short_arrays();
    return 0;
}

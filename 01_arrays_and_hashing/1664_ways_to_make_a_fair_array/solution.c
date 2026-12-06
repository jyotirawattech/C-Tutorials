#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* Output must be disjoint from the input span. */
bool count_fair_removals(const int32_t *values, size_t count, size_t *out)
{
    if (out == NULL || (count != 0 && values == NULL) ||
        count > INT32_MAX || count > SIZE_MAX / sizeof *values) {
        return false;
    }

    int64_t suffix = 0;
    for (size_t i = 0; i < count; ++i) {
        int64_t value = values[i];
        suffix = i % 2 == 0 ? suffix + value : suffix - value;
    }

    int64_t prefix = 0;
    size_t matches = 0;
    for (size_t i = 0; i < count; ++i) {
        int64_t value = values[i];
        bool even = i % 2 == 0;
        suffix = even ? suffix - value : suffix + value;
        matches += prefix == suffix;
        prefix = even ? prefix + value : prefix - value;
    }

    *out = matches;
    return true;
}

static size_t deletion_oracle(const int32_t *values, size_t count)
{
    size_t matches = 0;
    for (size_t removed = 0; removed < count; ++removed) {
        int64_t sums[2] = {0, 0};
        size_t remaining_index = 0;
        for (size_t i = 0; i < count; ++i) {
            if (i != removed) {
                sums[remaining_index++ % 2] += values[i];
            }
        }
        matches += sums[0] == sums[1];
    }
    return matches;
}

static size_t check_short_arrays(void)
{
    const int32_t alphabet[] = {INT32_MIN, -1, 0, INT32_MAX};
    int32_t values[6];
    size_t cases = 0;
    size_t combinations = 1;
    for (size_t count = 0; count <= 6; ++count) {
        for (size_t encoding = 0; encoding < combinations; ++encoding) {
            size_t digits = encoding;
            for (size_t i = 0; i < count; ++i) {
                values[i] = alphabet[digits % 4];
                digits /= 4;
            }
            size_t actual = SIZE_MAX;
            assert(count_fair_removals(values, count, &actual));
            assert(actual == deletion_oracle(values, count));
            ++cases;
        }
        combinations *= 4;
    }
    return cases;
}

int main(void)
{
    size_t result = SIZE_MAX;
    const int32_t example[] = {2, 1, 6, 4};
    assert(count_fair_removals(example, 4, &result) && result == 1);
    const int32_t repeated[] = {INT32_MIN, INT32_MIN, INT32_MIN};
    assert(count_fair_removals(repeated, 3, &result) && result == 3);
    const int32_t wide[] = {INT32_MIN, INT32_MAX, INT32_MIN, INT32_MAX};
    assert(count_fair_removals(wide, 4, &result) &&
           result == deletion_oracle(wide, 4));
    assert(count_fair_removals(NULL, 0, &result) && result == 0);
    assert(count_fair_removals(wide, 1, &result) && result == 1);
    assert(!count_fair_removals(NULL, 1, &result) && result == 1);
    assert(!count_fair_removals(example, SIZE_MAX, &result) && result == 1);
    assert(!count_fair_removals(example, 4, NULL));

    printf("%zu fair-removal oracle cases\n", check_short_arrays());
    return 0;
}

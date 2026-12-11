#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* For positive count, values points to count readable elements.
 * total points to one writable uint64_t separate from values.
 * A failure leaves the output unchanged.
 */
static bool robbery_total(const uint64_t *values, size_t count, uint64_t *total)
{
    if (total == NULL || (count != 0 && values == NULL)) {
        return false;
    }

    uint64_t two_back = 0;
    uint64_t one_back = 0;
    for (size_t i = 0; i < count; ++i) {
        if (values[i] > UINT64_MAX - two_back) {
            return false;
        }

        const uint64_t take = two_back + values[i];
        const uint64_t best = one_back > take ? one_back : take;
        two_back = one_back;
        one_back = best;
    }

    *total = one_back;
    return true;
}

enum { MAX_ORACLE_HOUSES = 8 };

/* Oracle inputs are capped at eight houses with values from zero to two. */
static uint64_t subset_optimum(const uint64_t *values, size_t count)
{
    const unsigned limit = 1U << count;
    uint64_t best = 0;
    for (unsigned mask = 0; mask < limit; ++mask) {
        if ((mask & (mask << 1U)) != 0) {
            continue;
        }

        uint64_t sum = 0;
        for (size_t i = 0; i < count; ++i) {
            if ((mask & (1U << i)) != 0) {
                sum += values[i];
            }
        }
        if (sum > best) {
            best = sum;
        }
    }
    return best;
}

static size_t check_small_arrays(void)
{
    uint64_t values[MAX_ORACLE_HOUSES];
    unsigned combinations = 1;
    size_t checked = 0;

    for (size_t count = 0; count <= MAX_ORACLE_HOUSES; ++count) {
        for (unsigned encoding = 0; encoding < combinations; ++encoding) {
            unsigned digits = encoding;
            for (size_t i = 0; i < count; ++i) {
                values[i] = digits % 3;
                digits /= 3;
            }

            uint64_t actual = UINT64_MAX;
            assert(robbery_total(values, count, &actual));
            assert(actual == subset_optimum(values, count));
            ++checked;
        }
        combinations *= 3;
    }

    return checked;
}

int main(void)
{
    const uint64_t ordinary[] = {2, 7, 9, 3, 1};
    const uint64_t adjacent_max[] = {UINT64_MAX, UINT64_MAX};
    const uint64_t exact_max[] = {UINT64_MAX - 1, UINT64_MAX - 2, 1};
    const uint64_t overflow[] = {UINT64_MAX, 0, 1};
    uint64_t total = 17;

    assert(robbery_total(ordinary, 5, &total) && total == 12);
    assert(robbery_total(NULL, 0, &total) && total == 0);
    assert(robbery_total(adjacent_max, 2, &total) && total == UINT64_MAX);
    assert(robbery_total(exact_max, 3, &total) && total == UINT64_MAX);

    total = 17;
    assert(!robbery_total(overflow, 3, &total) && total == 17);
    assert(!robbery_total(NULL, 1, &total) && total == 17);
    assert(!robbery_total(ordinary, 5, NULL));

    const size_t checked = check_small_arrays();
    assert(checked == 9841);
    printf("%zu house-robber oracle cases\n", checked);
    return 0;
}

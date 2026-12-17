#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/*
 * For nonempty input, colors and costs each contain count readable elements.
 * total_out points to a separate writable uint64_t. On failure, leave it alone.
 */
bool minimum_rope_removal_cost(const char *colors, const uint64_t *costs,
                              size_t count, uint64_t *total_out)
{
    if (!total_out || count > SIZE_MAX / sizeof(*costs)
        || (count != 0 && (!colors || !costs))) {
        return false;
    }
    if (count == 0) {
        *total_out = 0;
        return true;
    }

    uint64_t total = 0;
    uint64_t kept_cost = costs[0];
    for (size_t i = 1; i < count; ++i) {
        if (colors[i] != colors[i - 1]) {
            kept_cost = costs[i];
            continue;
        }

        uint64_t removed_cost = costs[i];
        if (removed_cost > kept_cost) {
            removed_cost = kept_cost;
            kept_cost = costs[i];
        }
        if (UINT64_MAX - total < removed_cost) {
            return false;
        }
        total += removed_cost;
    }

    *total_out = total;
    return true;
}

enum { MAX_ORACLE_COUNT = 5 };

/* Exhaustively try which beads to keep. Only used for small, low-cost inputs. */
static uint64_t subset_oracle(const char *colors, const uint64_t *costs, size_t n)
{
    uint64_t best = UINT64_MAX;
    for (unsigned keep = 0; keep < (1u << n); ++keep) {
        bool valid = true;
        bool have_prev = false;
        char prev = 0;
        uint64_t removed = 0;
        for (size_t i = 0; i < n; ++i) {
            if ((keep & (1u << i)) == 0) {
                removed += costs[i];
                continue;
            }
            if (have_prev && prev == colors[i]) {
                valid = false;
                break;
            }
            prev = colors[i];
            have_prev = true;
        }
        if (valid && removed < best) {
            best = removed;
        }
    }
    return best;
}

static size_t check_small_inputs(void)
{
    const char palette[] = { '\0', 'a', 'b' };
    const uint64_t choices[] = { 0, 1, 3 };
    char colors[MAX_ORACLE_COUNT];
    uint64_t costs[MAX_ORACLE_COUNT];
    size_t cases = 0;
    size_t arrangements = 1;
    for (size_t n = 0; n <= MAX_ORACLE_COUNT; ++n) {
        for (size_t code = 0; code < arrangements; ++code) {
            size_t digits = code;
            for (size_t i = 0; i < n; ++i) {
                colors[i] = palette[digits % 3];
                digits /= 3;
                costs[i] = choices[digits % 3];
                digits /= 3;
            }

            char original_colors[MAX_ORACLE_COUNT];
            uint64_t original_costs[MAX_ORACLE_COUNT];
            memcpy(original_colors, colors, n);
            memcpy(original_costs, costs, n * sizeof(*costs));

            uint64_t result = UINT64_MAX;
            uint64_t expected = subset_oracle(colors, costs, n);
            assert(minimum_rope_removal_cost(colors, costs, n, &result));
            assert(result == expected);
            assert(memcmp(colors, original_colors, n) == 0);
            assert(memcmp(costs, original_costs, n * sizeof(*costs)) == 0);
            ++cases;
        }
        arrangements *= 9;
    }
    return cases;
}

int main(void)
{
    const uint64_t sample[] = { 1, 2, 3, 4, 5 };
    const uint64_t large[] = { UINT64_MAX, UINT64_MAX, 1, 1 };
    const uint64_t exact[] = { UINT64_MAX, UINT64_MAX - 1, 1, 1 };
    uint64_t out = 123;

    assert(minimum_rope_removal_cost("abaac", sample, 5, &out));
    assert(out == 3);
    assert(minimum_rope_removal_cost(NULL, NULL, 0, &out));
    assert(out == 0);
    assert(minimum_rope_removal_cost("aabb", exact, 4, &out));
    assert(out == UINT64_MAX);
    /* The sum of all inputs overflows even though the removal cost fits. */
    assert(minimum_rope_removal_cost("abab", large, 4, &out));
    assert(out == 0);

    out = 123;
    assert(!minimum_rope_removal_cost("aabb", large, 4, &out));
    assert(out == 123);
    assert(!minimum_rope_removal_cost(NULL, sample, 1, &out));
    assert(!minimum_rope_removal_cost("a", NULL, 1, &out));
    assert(!minimum_rope_removal_cost("a", sample,
                                     SIZE_MAX / sizeof(*sample) + 1, &out));
    assert(out == 123);
    assert(!minimum_rope_removal_cost(NULL, NULL, 0, NULL));

    size_t cases = check_small_inputs();
    assert(cases == 66430);
    printf("PASS: %zu exhaustive rope cases and checked uint64_t boundaries\n", cases);
    return 0;
}

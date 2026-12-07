#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static uint64_t integer_root(uint32_t target)
{
    uint64_t low = 0;
    uint64_t high = UINT64_C(65536);

    while (high - low > 1) {
        uint64_t middle = low + (high - low) / 2;
        if (middle * middle <= target) {
            low = middle;
        } else {
            high = middle;
        }
    }
    return low;
}

bool is_square_sum(uint32_t target)
{
    uint64_t left = 0;
    uint64_t right = integer_root(target);
    uint64_t left_square = 0;
    uint64_t right_square = right * right;

    while (left <= right) {
        uint64_t total = left_square + right_square;

        if (total == target) {
            return true;
        }
        if (total < target) {
            left_square += 2 * left + 1;
            ++left;
        } else {
            right_square -= 2 * right - 1;
            --right;
        }
    }
    return false;
}

int main(void)
{
    enum { ORACLE_MAX = 10000 };
    bool represented[ORACLE_MAX + 1] = {false};

    for (uint64_t a = 0; a * a <= ORACLE_MAX; ++a) {
        for (uint64_t b = 0; a * a + b * b <= ORACLE_MAX; ++b) {
            represented[a * a + b * b] = true;
        }
    }
    for (uint32_t target = 0; target <= ORACLE_MAX; ++target) {
        assert(is_square_sum(target) == represented[target]);
    }

    assert(integer_root(UINT32_MAX) == UINT64_C(65535));
    assert(is_square_sum(UINT32_C(4294836225)));
    assert(is_square_sum(UINT32_C(4294836226)));
    assert(!is_square_sum((uint32_t)INT32_MAX));
    assert(!is_square_sum(UINT32_MAX));
    assert(!is_square_sum(UINT32_C(1000003)));

    puts("10001 square-sum oracle cases");
    return 0;
}

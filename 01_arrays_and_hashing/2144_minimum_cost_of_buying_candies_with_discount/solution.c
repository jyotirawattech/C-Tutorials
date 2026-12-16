#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_PRICE = 100 };

/* prices and total_out are caller-owned and disjoint. The first count prices
 * must be readable within capacity. Any checked failure preserves *total_out.
 */
static bool minimum_discount_cost(const int *prices, size_t count,
                                  size_t capacity, size_t *total_out)
{
    if (total_out == NULL || count > capacity ||
        capacity > SIZE_MAX / sizeof(*prices) ||
        (prices == NULL && capacity != 0)) {
        return false;
    }

    size_t frequency[MAX_PRICE + 1] = {0};
    for (size_t i = 0; i < count; ++i) {
        const int price = prices[i];
        if (price < 1 || price > MAX_PRICE) {
            return false;
        }
        ++frequency[price];
    }

    size_t total = 0;
    size_t phase = 0;
    for (size_t price = MAX_PRICE; price != 0; --price) {
        const size_t candies = frequency[price];
        if (candies == 0) {
            continue;
        }
        /* Split full groups from the tail so phase + candies cannot overflow. */
        const size_t partial = phase + candies % 3;
        const size_t free_count = candies / 3 + partial / 3;
        const size_t paid_count = candies - free_count;
        if (paid_count > (SIZE_MAX - total) / price) {
            return false;
        }
        total += paid_count * price;
        phase = partial % 3;
    }

    *total_out = total;
    return true;
}

enum { MAX_SHORT_COUNT = 6 };

static int compare_descending(const void *left, const void *right)
{
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (b > a) - (b < a);
}

static size_t sorted_cost(const int *prices, size_t count)
{
    int sorted[MAX_SHORT_COUNT] = {0};
    assert(count <= MAX_SHORT_COUNT);
    memcpy(sorted, prices, count * sizeof(*prices));
    qsort(sorted, count, sizeof(*sorted), compare_descending);
    size_t total = 0;
    for (size_t i = 0; i < count; ++i) {
        if (i % 3 != 2) {
            total += (size_t)sorted[i];
        }
    }
    return total;
}

static size_t check_all_short_arrays(int *prices, size_t count)
{
    static const int alphabet[] = {1, 2, 3, 99, MAX_PRICE};
    int before[MAX_SHORT_COUNT];
    memcpy(before, prices, count * sizeof(*prices));
    size_t output_guard[] = {17, SIZE_MAX, 19};
    assert(minimum_discount_cost(prices, count, MAX_SHORT_COUNT, &output_guard[1]));
    assert(output_guard[1] == sorted_cost(prices, count));
    assert(output_guard[0] == 17 && output_guard[2] == 19);
    assert(memcmp(prices, before, count * sizeof(*prices)) == 0);

    size_t cases = 1;
    if (count < MAX_SHORT_COUNT) {
        for (size_t i = 0; i < sizeof(alphabet) / sizeof(*alphabet); ++i) {
            prices[count] = alphabet[i];
            cases += check_all_short_arrays(prices, count + 1);
        }
    }
    return cases;
}

int main(void)
{
    size_t total = SIZE_MAX;
    const int mixed[] = {6, 5, 7, 9, 2, 2};
    assert(minimum_discount_cost(mixed, 6, 6, &total) && total == 23);
    assert(minimum_discount_cost(NULL, 0, 0, &total) && total == 0);

    int equal[100];
    for (size_t i = 0; i < sizeof(equal) / sizeof(*equal); ++i) {
        equal[i] = MAX_PRICE;
    }
    assert(minimum_discount_cost(equal, 100, 100, &total) && total == 6700);

    const int invalid_low[] = {MAX_PRICE, 99, 0};
    const int invalid_high[] = {MAX_PRICE + 1};
    const int invalid_negative[] = {-1};
    total = 73;
    assert(!minimum_discount_cost(invalid_low, 3, 3, &total) && total == 73);
    assert(!minimum_discount_cost(invalid_high, 1, 1, &total) && total == 73);
    assert(!minimum_discount_cost(invalid_negative, 1, 1, &total) && total == 73);
    assert(!minimum_discount_cost(mixed, 6, 5, &total) && total == 73);
    assert(!minimum_discount_cost(NULL, 1, 1, &total) && total == 73);
    assert(!minimum_discount_cost(NULL, 0, 1, &total) && total == 73);
    assert(!minimum_discount_cost(mixed, 6, 6, NULL));
    assert(!minimum_discount_cost(mixed, 0, SIZE_MAX, &total) && total == 73);

    int prices[MAX_SHORT_COUNT] = {0};
    const size_t cases = check_all_short_arrays(prices, 0);
    assert(cases == 19531);
    printf("%zu exhaustive candy arrays passed\n", cases);
    return 0;
}

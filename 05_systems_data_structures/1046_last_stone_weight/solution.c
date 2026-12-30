#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Supply disjoint input, scratch and result storage. Nonempty input needs
 * one bucket per weight from zero through the observed maximum. Rejected
 * inputs leave both scratch and result unchanged. */
static bool last_stone_weight(const int *weights, size_t count, size_t *buckets,
                              size_t bucket_capacity, int *result) {
    if (result == NULL) {
        return false;
    }
    if (count == 0) {
        *result = 0;
        return true;
    }
    if (weights == NULL || buckets == NULL || count > SIZE_MAX / sizeof(*weights) ||
        bucket_capacity > SIZE_MAX / sizeof(*buckets)) {
        return false;
    }

    int maximum = 0;
    for (size_t i = 0; i < count; ++i) {
        if (weights[i] <= 0) {
            return false;
        }
        if (weights[i] > maximum) {
            maximum = weights[i];
        }
    }
    if ((uintmax_t)maximum >= bucket_capacity) {
        return false;
    }

    size_t used_buckets = (size_t)maximum + 1;
    memset(buckets, 0, used_buckets * sizeof(*buckets));
    for (size_t i = 0; i < count; ++i) {
        ++buckets[weights[i]];
    }

    int pending = 0;
    for (int weight = maximum; weight > 0; --weight) {
        /* All other stones heavier than this bucket have been consumed.
         * A heavy remainder stays pending so the cursor never moves up. */
        while (pending != 0 && buckets[weight] != 0) {
            --buckets[weight];
            pending -= weight;
            if (pending > 0 && pending < weight) {
                ++buckets[pending];
                pending = 0;
            }
        }
        if (pending == 0) {
            // Each equal pair disappears. Only the count's parity matters.
            pending = buckets[weight] % 2 == 0 ? 0 : weight;
            buckets[weight] = 0;
        }
    }
    *result = pending;
    return true;
}

static int pop_heaviest_for_oracle(int *stones, size_t *count) {
    size_t largest = 0;
    for (size_t i = 1; i < *count; ++i) {
        if (stones[i] > stones[largest]) {
            largest = i;
        }
    }
    int weight = stones[largest];
    --*count;
    stones[largest] = stones[*count];
    return weight;
}

static int repeated_scan_oracle(const int *weights, size_t count) {
    int stones[30];
    assert(count <= sizeof(stones) / sizeof(stones[0]));
    if (count == 0) {
        return 0;
    }
    memcpy(stones, weights, count * sizeof(*stones));
    while (count > 1) {
        int larger = pop_heaviest_for_oracle(stones, &count);
        int smaller = pop_heaviest_for_oracle(stones, &count);
        if (larger != smaller) {
            stones[count++] = larger - smaller;
        }
    }
    return count == 0 ? 0 : stones[0];
}

static void test_known_outcomes(void) {
    size_t buckets[1026];
    size_t capacity = sizeof(buckets) / sizeof(buckets[0]);
    int result = -1;
    const int example[] = {2, 7, 4, 1, 8, 1};
    assert(last_stone_weight(example, 6, buckets, capacity, &result) && result == 1);

    const int heavy_remainders[] = {12, 3, 3, 3, 3, 2};
    assert(last_stone_weight(heavy_remainders, 6, buckets, capacity, &result) && result == 2);
    const int lighter_remainder_matches[] = {9, 6, 3, 2};
    assert(last_stone_weight(lighter_remainder_matches, 4, buckets, capacity, &result) &&
           result == 2);

    const int sparse[] = {1024, 2, 2, 1};
    buckets[1025] = 99;
    assert(last_stone_weight(sparse, 4, buckets, capacity, &result) && result == 1019);
    assert(buckets[1025] == 99);

    int ones[30];
    for (size_t i = 0; i < 30; ++i) {
        ones[i] = 1;
    }
    assert(last_stone_weight(ones, 30, buckets, 2, &result) && result == 0);
    assert(last_stone_weight(ones, 29, buckets, 2, &result) && result == 1);
    assert(last_stone_weight(NULL, 0, NULL, 0, &result) && result == 0);
}

static void test_rejected_inputs(void) {
    size_t buckets[] = {71, 72, 73, 74};
    const size_t expected[] = {71, 72, 73, 74};
    int result = 99;
    const int good[] = {1, 3};
    const int zero[] = {1, 0};
    const int negative[] = {1, INT_MIN};
    const int out_of_scratch[] = {INT_MAX};
    assert(!last_stone_weight(NULL, 0, NULL, 0, NULL));
    assert(!last_stone_weight(good, 2, buckets, 4, NULL));
    assert(!last_stone_weight(NULL, 2, buckets, 4, &result));
    assert(!last_stone_weight(good, 2, NULL, 4, &result));
    assert(!last_stone_weight(good, 2, buckets, 3, &result));
    assert(!last_stone_weight(good, 2, buckets, 0, &result));
    assert(!last_stone_weight(zero, 2, buckets, 4, &result));
    assert(!last_stone_weight(negative, 2, buckets, 4, &result));
    assert(!last_stone_weight(out_of_scratch, 1, buckets, 4, &result));
    if (sizeof(*good) > 1) {
        assert(!last_stone_weight(good, SIZE_MAX, buckets, 4, &result));
    }
    if (sizeof(*buckets) > 1) {
        assert(!last_stone_weight(good, 2, buckets, SIZE_MAX, &result));
    }
    assert(result == 99 && memcmp(buckets, expected, sizeof(buckets)) == 0);
}

static void test_exhaustive_small_inputs(void) {
    enum { MAX_LENGTH = 6, MAX_WEIGHT = 5 };
    for (size_t count = 0, cases = 1; count <= MAX_LENGTH; ++count, cases *= MAX_WEIGHT) {
        for (size_t id = 0; id < cases; ++id) {
            int weights[MAX_LENGTH];
            size_t code = id;
            for (size_t i = 0; i < count; ++i) {
                weights[i] = (int)(code % MAX_WEIGHT) + 1;
                code /= MAX_WEIGHT;
            }
            int expected = repeated_scan_oracle(weights, count);
            int result = -1;
            size_t buckets[MAX_WEIGHT + 1];
            assert(last_stone_weight(weights, count, buckets, MAX_WEIGHT + 1, &result));
            assert(result == expected);
            code = id;
            for (size_t i = 0; i < count; ++i) {
                assert(weights[i] == (int)(code % MAX_WEIGHT) + 1);
                code /= MAX_WEIGHT;
            }
        }
    }
}

int main(void) {
    test_known_outcomes();
    test_rejected_inputs();
    test_exhaustive_small_inputs();
    puts("Stone weight histogram tests passed.");
    return 0;
}

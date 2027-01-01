#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static unsigned char bit_mask(size_t index)
{
    return (unsigned char)(1u << (index % CHAR_BIT));
}

/* Caller buffers are disjoint. Nonempty input needs ceil(count / CHAR_BIT)
 * bytes of scratch. Checked failures leave scratch and result unchanged. */
static bool first_missing_positive(const int *values, size_t count,
                                   unsigned char *seen, size_t seen_capacity,
                                   size_t *result)
{
    if (result == NULL || count == SIZE_MAX ||
        count > SIZE_MAX / sizeof(*values)) {
        return false;
    }
    if (count == 0) {
        *result = 1;
        return true;
    }

    const size_t bytes = count / CHAR_BIT + (count % CHAR_BIT != 0);
    if (values == NULL || seen == NULL || seen_capacity < bytes) {
        return false;
    }

    memset(seen, 0, bytes);
    for (size_t i = 0; i < count; ++i) {
        const int value = values[i];
        if (value > 0 && (uintmax_t)value <= (uintmax_t)count) {
            const size_t index = (size_t)value - 1;
            seen[index / CHAR_BIT] |= bit_mask(index);
        }
    }
    for (size_t index = 0; index < count; ++index) {
        if ((seen[index / CHAR_BIT] & bit_mask(index)) == 0) {
            *result = index + 1;
            return true;
        }
    }

    *result = count + 1;
    return true;
}

static size_t brute_force(const int *values, size_t count)
{
    for (size_t candidate = 1; candidate <= count; ++candidate) {
        bool present = false;
        for (size_t i = 0; i < count; ++i) {
            if (values[i] == (int)candidate) {
                present = true;
                break;
            }
        }
        if (!present) {
            return candidate;
        }
    }
    return count + 1;
}

static void check_example(const int *values, size_t count, size_t expected)
{
    int input_copy[8];
    unsigned char scratch[3] = {0xA5, 0xA5, 0xA5};
    size_t result = 0;
    assert(count <= sizeof(input_copy) / sizeof(input_copy[0]));
    memcpy(input_copy, values, count * sizeof(*values));

    assert(first_missing_positive(values, count, scratch, sizeof(scratch), &result));
    assert(result == expected);
    assert(memcmp(input_copy, values, count * sizeof(*values)) == 0);
    assert(scratch[1] == 0xA5 && scratch[2] == 0xA5);
}

static void test_examples(void)
{
    const int gap[] = {3, 4, -1, 1};
    const int permutation[] = {2, 3, 4, 5, 6, 7, 8, 1};
    const int duplicates[] = {2, 2, 1, 1, 0};
    const int limits[] = {INT_MIN, 0, INT_MAX, 1};
    const int bitset_reuse[] = {1, 2};
    const int no_ones[] = {2, 2};
    unsigned char scratch[1] = {0xA5};
    size_t result = 0;

    check_example(gap, sizeof(gap) / sizeof(gap[0]), 2);
    check_example(permutation, sizeof(permutation) / sizeof(permutation[0]), 9);
    check_example(duplicates, sizeof(duplicates) / sizeof(duplicates[0]), 3);
    check_example(limits, sizeof(limits) / sizeof(limits[0]), 2);

    assert(first_missing_positive(NULL, 0, NULL, 0, &result) && result == 1);
    assert(first_missing_positive(bitset_reuse, 2, scratch, 1, &result) && result == 3);
    assert(first_missing_positive(no_ones, 2, scratch, 1, &result) && result == 1);
}

static void test_byte_boundary(void)
{
    int values[CHAR_BIT + 1];
    unsigned char scratch[3] = {0xA5, 0xA5, 0xA5};
    const size_t count = sizeof(values) / sizeof(values[0]);
    size_t result = 0;
    for (size_t i = 0; i < count; ++i) {
        values[i] = (int)(i + 1);
    }

    assert(first_missing_positive(values, count, scratch, 2, &result));
    assert(result == count + 1);
    assert(scratch[0] == UCHAR_MAX && scratch[1] == 1 && scratch[2] == 0xA5);

    values[count - 1] = 0;
    assert(first_missing_positive(values, count, scratch, 2, &result));
    assert(result == count);
    assert(scratch[0] == UCHAR_MAX && scratch[1] == 0 && scratch[2] == 0xA5);
}

static void test_invalid_arguments(void)
{
    const int values[] = {1};
    unsigned char scratch[] = {0xA5, 0x5A};
    const unsigned char original[] = {0xA5, 0x5A};
    size_t result = 77;

    assert(!first_missing_positive(values, 1, scratch, 2, NULL));
    assert(!first_missing_positive(NULL, 0, NULL, 0, NULL));
    assert(!first_missing_positive(NULL, 1, scratch, 2, &result));
    assert(!first_missing_positive(values, 1, NULL, 2, &result));
    assert(!first_missing_positive(values, 1, scratch, 0, &result));
    assert(!first_missing_positive(values, SIZE_MAX, scratch, 2, &result));
    if (sizeof(*values) > 1) {
        const size_t too_many_ints = SIZE_MAX / sizeof(*values) + 1;
        assert(!first_missing_positive(values, too_many_ints, scratch, 2, &result));
    }
    assert(memcmp(scratch, original, sizeof(scratch)) == 0);
    assert(result == 77);
}

static void test_small_arrays(void)
{
    const int alphabet[] = {-1, 0, 1, 2, 3, 4, 6};
    const size_t alphabet_count = sizeof(alphabet) / sizeof(alphabet[0]);
    int values[6];
    size_t permutations = 1;
    for (size_t count = 0; count <= sizeof(values) / sizeof(values[0]); ++count) {
        for (size_t encoded = 0; encoded < permutations; ++encoded) {
            size_t digits = encoded;
            for (size_t i = 0; i < count; ++i) {
                values[i] = alphabet[digits % alphabet_count];
                digits /= alphabet_count;
            }
            check_example(values, count, brute_force(values, count));
        }
        permutations *= alphabet_count;
    }
}

int main(void)
{
    test_examples();
    test_byte_boundary();
    test_invalid_arguments();
    test_small_arrays();
    puts("First missing positive bitmap tests passed.");
    return 0;
}

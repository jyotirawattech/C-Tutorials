#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    REPEAT_MATCH_FOUND,
    REPEAT_MATCH_ABSENT,
    REPEAT_MATCH_INVALID,
    REPEAT_MATCH_NO_MEMORY
} RepeatMatchStatus;

static size_t advance_match(const unsigned char *needle, const size_t *prefix,
                            size_t matched, unsigned char byte)
{
    while (matched != 0 && needle[matched] != byte) {
        matched = prefix[matched - 1];
    }
    return matched + (needle[matched] == byte);
}

static RepeatMatchStatus minimum_repetitions_with_allocator(
    const unsigned char *base, size_t base_length, const unsigned char *needle,
    size_t needle_length, size_t *repetitions, void *(*allocate)(size_t))
{
    if (repetitions == NULL || (base == NULL && base_length != 0) ||
        (needle == NULL && needle_length != 0)) {
        return REPEAT_MATCH_INVALID;
    }
    if (needle_length == 0) {
        *repetitions = 0;
        return REPEAT_MATCH_FOUND;
    }
    if (base_length == 0) {
        return REPEAT_MATCH_ABSENT;
    }
    if (base_length > SIZE_MAX - (needle_length - 1) ||
        needle_length > SIZE_MAX / sizeof(size_t)) {
        return REPEAT_MATCH_INVALID;
    }

    size_t *prefix = allocate(needle_length * sizeof(*prefix));
    if (prefix == NULL) {
        return REPEAT_MATCH_NO_MEMORY;
    }
    prefix[0] = 0;
    for (size_t i = 1; i < needle_length; ++i) {
        prefix[i] = advance_match(needle, prefix, prefix[i - 1], needle[i]);
    }

    /* Every match can start within the first copy of base. */
    const size_t scan_length = base_length + (needle_length - 1);
    size_t base_index = 0;
    size_t matched = 0;
    for (size_t i = 0; i < scan_length; ++i) {
        matched = advance_match(needle, prefix, matched, base[base_index]);
        if (matched == needle_length) {
            const size_t consumed = i + 1;
            free(prefix);
            *repetitions = consumed / base_length + (consumed % base_length != 0);
            return REPEAT_MATCH_FOUND;
        }
        if (++base_index == base_length) {
            base_index = 0;
        }
    }

    free(prefix);
    return REPEAT_MATCH_ABSENT;
}

/* A successful match writes the minimum copy count. Other statuses keep it. */
RepeatMatchStatus minimum_repetitions(const unsigned char *base, size_t base_length,
                                      const unsigned char *needle, size_t needle_length,
                                      size_t *repetitions)
{
    return minimum_repetitions_with_allocator(base, base_length, needle, needle_length,
                                             repetitions, malloc);
}

/* Bounded test oracle: compare bytes at each start for increasing copy counts. */
static RepeatMatchStatus direct_match(const unsigned char *base, size_t base_length,
                                      const unsigned char *needle, size_t needle_length,
                                      size_t *repetitions)
{
    if (needle_length == 0) {
        *repetitions = 0;
        return REPEAT_MATCH_FOUND;
    }
    if (base_length == 0) {
        return REPEAT_MATCH_ABSENT;
    }
    for (size_t copies = 1; copies <= needle_length + 1; ++copies) {
        const size_t text_length = copies * base_length;
        if (text_length < needle_length) {
            continue;
        }
        for (size_t start = 0; start <= text_length - needle_length; ++start) {
            size_t matched = 0;
            while (matched < needle_length &&
                   base[(start + matched) % base_length] == needle[matched]) {
                ++matched;
            }
            if (matched == needle_length) {
                *repetitions = copies;
                return REPEAT_MATCH_FOUND;
            }
        }
    }
    return REPEAT_MATCH_ABSENT;
}

static void decode_bytes(unsigned char *bytes, size_t length, unsigned int mask)
{
    for (size_t i = 0; i < length; ++i) {
        bytes[i] = (mask & (1u << i)) != 0 ? 0xff : 0;
    }
}

static size_t check_all_small_inputs(void)
{
    unsigned char base[4];
    unsigned char needle[6];
    size_t cases = 0;
    for (size_t n = 0; n <= sizeof(base); ++n) {
        for (unsigned int b = 0; b < (1u << n); ++b) {
            decode_bytes(base, n, b);
            for (size_t m = 0; m <= sizeof(needle); ++m) {
                for (unsigned int p = 0; p < (1u << m); ++p) {
                    decode_bytes(needle, m, p);
                    size_t expected = SIZE_MAX;
                    size_t actual = SIZE_MAX;
                    const RepeatMatchStatus status =
                        direct_match(base, n, needle, m, &expected);
                    assert(minimum_repetitions(base, n, needle, m, &actual) == status);
                    assert(actual == expected);
                    ++cases;
                }
            }
        }
    }
    return cases;
}

static size_t allocation_calls;
static size_t requested_bytes;

static void *decline_allocation(size_t bytes)
{
    ++allocation_calls;
    requested_bytes = bytes;
    return NULL;
}

int main(void)
{
    const unsigned char base[] = "abcd";
    const unsigned char crossing[] = "cdabcdab";
    size_t repeats = SIZE_MAX;
    assert(minimum_repetitions(base, 4, crossing, 8, &repeats) == REPEAT_MATCH_FOUND);
    assert(repeats == 3);

    const unsigned char repeated_prefix[] = "aaaab";
    const unsigned char fallback[] = "aaabaa";
    assert(minimum_repetitions(repeated_prefix, 5, fallback, 6, &repeats) ==
           REPEAT_MATCH_FOUND);
    assert(repeats == 2);

    const unsigned char binary_base[] = {0, 0x80, 0xff};
    const unsigned char binary_needle[] = {0xff, 0, 0x80};
    assert(minimum_repetitions(binary_base, 3, binary_needle, 3, &repeats) ==
           REPEAT_MATCH_FOUND);
    assert(repeats == 2);

    repeats = SIZE_MAX;
    const unsigned char absent[] = "xy";
    assert(minimum_repetitions(base, 4, absent, 2, &repeats) == REPEAT_MATCH_ABSENT);
    assert(minimum_repetitions(NULL, 1, absent, 2, &repeats) == REPEAT_MATCH_INVALID);
    assert(minimum_repetitions(base, 4, NULL, 1, &repeats) == REPEAT_MATCH_INVALID);
    assert(minimum_repetitions(base, 4, crossing, 8, NULL) == REPEAT_MATCH_INVALID);
    assert(minimum_repetitions(base, SIZE_MAX, absent, 2, &repeats) ==
           REPEAT_MATCH_INVALID);
    if (sizeof(size_t) > 1) {
        const size_t too_many_entries = SIZE_MAX / sizeof(size_t) + 1;
        assert(minimum_repetitions(base, 1, absent, too_many_entries, &repeats) ==
               REPEAT_MATCH_INVALID);
    }
    assert(repeats == SIZE_MAX);

    assert(minimum_repetitions_with_allocator(NULL, 0, absent, 2, &repeats,
                                             decline_allocation) == REPEAT_MATCH_ABSENT);
    assert(repeats == SIZE_MAX && allocation_calls == 0);
    assert(minimum_repetitions_with_allocator(NULL, 0, NULL, 0, &repeats,
                                             decline_allocation) == REPEAT_MATCH_FOUND);
    assert(repeats == 0 && allocation_calls == 0);
    assert(minimum_repetitions_with_allocator(base, 4, crossing, 8, &repeats,
                                             decline_allocation) == REPEAT_MATCH_NO_MEMORY);
    assert(repeats == 0 && allocation_calls == 1 && requested_bytes == 8 * sizeof(size_t));

    const size_t cases = check_all_small_inputs();
    assert(cases == 3937);
    printf("Virtual repeat tests passed: %zu exhaustive byte pairs and allocation checks\n",
           cases);
    return 0;
}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Valid input spans may share storage. The destination must be disjoint
 * from both and have at least capacity writable bytes. */
bool merge_alternating(const char *left, size_t left_len,
                       const char *right, size_t right_len,
                       char *dest, size_t capacity)
{
    if ((left == NULL && left_len != 0) ||
        (right == NULL && right_len != 0) ||
        dest == NULL || left_len > SIZE_MAX - right_len) {
        return false;
    }
    size_t length = left_len + right_len;
    if (length >= capacity) {
        return false;
    }

    size_t paired = left_len < right_len ? left_len : right_len;
    size_t out = 0;
    for (size_t i = 0; i < paired; ++i) {
        dest[out++] = left[i];
        dest[out++] = right[i];
    }
    for (size_t i = paired; i < left_len; ++i) {
        dest[out++] = left[i];
    }
    for (size_t i = paired; i < right_len; ++i) {
        dest[out++] = right[i];
    }
    dest[out] = '\0';
    return true;
}

static void decode(char *bytes, size_t length, size_t code)
{
    const char alphabet[] = {'\0', 'a', 'b'};
    for (size_t i = 0; i < length; ++i) {
        bytes[i] = alphabet[code % 3];
        code /= 3;
    }
}

static char expected_byte(const char *left, size_t left_len,
                          const char *right, size_t right_len, size_t index)
{
    size_t paired = left_len < right_len ? left_len : right_len;
    if (index < 2 * paired) {
        return index % 2 == 0 ? left[index / 2] : right[index / 2];
    }
    return (left_len > right_len ? left : right)[index - paired];
}

static size_t check_short_spans(void)
{
    char left[4];
    char right[4];
    size_t cases = 0;
    size_t left_choices = 1;
    for (size_t m = 0; m <= sizeof left; ++m, left_choices *= 3) {
        size_t right_choices = 1;
        for (size_t n = 0; n <= sizeof right; ++n, right_choices *= 3) {
            for (size_t a = 0; a < left_choices; ++a) {
                decode(left, m, a);
                for (size_t b = 0; b < right_choices; ++b) {
                    decode(right, n, b);
                    char guarded[11];
                    memset(guarded, '!', sizeof guarded);
                    char *dest = guarded + 1;
                    assert(merge_alternating(left, m, right, n, dest, m + n + 1));
                    for (size_t i = 0; i < m + n; ++i) {
                        assert(dest[i] == expected_byte(left, m, right, n, i));
                    }
                    assert(dest[m + n] == '\0');
                    assert(guarded[0] == '!' && dest[m + n + 1] == '!');
                    ++cases;
                }
            }
        }
    }
    return cases;
}

int main(void)
{
    char dest[8] = "guard";
    assert(merge_alternating("ab", 2, "XYZ", 3, dest, sizeof dest));
    assert(strcmp(dest, "aXbYZ") == 0);
    assert(merge_alternating(NULL, 0, NULL, 0, dest, 1) && dest[0] == '\0');
    assert(merge_alternating(NULL, 0, "Z", 1, dest, 2) && strcmp(dest, "Z") == 0);
    const char shared[] = "ab";
    assert(merge_alternating(shared, 2, shared + 1, 1, dest, 4));
    assert(strcmp(dest, "abb") == 0);

    memset(dest, '!', sizeof dest);
    assert(!merge_alternating("ab", 2, "XYZ", 3, dest, 5));
    assert(!merge_alternating(NULL, 0, NULL, 0, dest, 0));
    assert(!merge_alternating(NULL, 1, "X", 1, dest, sizeof dest));
    assert(!merge_alternating("a", 1, NULL, 1, dest, sizeof dest));
    assert(!merge_alternating("a", 1, "X", 1, NULL, sizeof dest));
    assert(!merge_alternating("a", SIZE_MAX, "X", 1, dest, sizeof dest));
    assert(!merge_alternating("a", SIZE_MAX, NULL, 0, dest, SIZE_MAX));
    for (size_t i = 0; i < sizeof dest; ++i) {
        assert(dest[i] == '!');
    }

    printf("%zu alternating merge oracle cases\n", check_short_spans());
    return 0;
}

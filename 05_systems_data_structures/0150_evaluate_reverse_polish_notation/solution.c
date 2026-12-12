#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static bool parse_i32(const char *token, int32_t *value)
{
    const bool negative = *token == '-';
    if (negative || *token == '+') {
        ++token;
    }
    if (*token < '0' || *token > '9') {
        return false;
    }

    const int64_t limit = negative ? -(int64_t)INT32_MIN : INT32_MAX;
    int64_t magnitude = 0;
    do {
        magnitude = magnitude * 10 + (*token - '0');
        if (magnitude > limit) {
            return false;
        }
        ++token;
    } while (*token >= '0' && *token <= '9');

    if (*token != '\0') {
        return false;
    }
    *value = (int32_t)(negative ? -magnitude : magnitude);
    return true;
}

static bool apply_operator(char op, int64_t left, int64_t right, int32_t *value)
{
    int64_t wide;
    switch (op) {
    case '+':
        wide = left + right;
        break;
    case '-':
        wide = left - right;
        break;
    case '*':
        wide = left * right;
        break;
    case '/':
        if (right == 0) {
            return false;
        }
        wide = left / right;
        break;
    default:
        return false;
    }
    if (wide < INT32_MIN || wide > INT32_MAX) {
        return false;
    }
    *value = (int32_t)wide;
    return true;
}

/* tokens refers to count pointers to readable NUL-terminated strings.
 * scratch has capacity writable slots and is disjoint from tokens and result.
 * A failure leaves result unchanged. Scratch may be modified.
 */
static bool eval_rpn_checked(const char *const *tokens, size_t count,
                             int32_t *scratch, size_t capacity, int32_t *result)
{
    if (tokens == NULL || scratch == NULL || result == NULL || count == 0) {
        return false;
    }

    size_t depth = 0;
    for (size_t i = 0; i < count; ++i) {
        const char *token = tokens[i];
        if (token == NULL || token[0] == '\0') {
            return false;
        }

        if (token[1] == '\0' && strchr("+-*/", token[0]) != NULL) {
            if (depth < 2 ||
                !apply_operator(token[0], scratch[depth - 2], scratch[depth - 1],
                                &scratch[depth - 2])) {
                return false;
            }
            --depth;
        } else {
            if (depth == capacity || !parse_i32(token, &scratch[depth])) {
                return false;
            }
            ++depth;
        }
    }

    if (depth != 1) {
        return false;
    }
    *result = scratch[0];
    return true;
}

static void check_failure(const char *const *tokens, size_t count, size_t capacity)
{
    int32_t guarded[5] = {123, 0, 0, 0, 987};
    int32_t result = 42;
    assert(!eval_rpn_checked(tokens, count, guarded + 1, capacity, &result));
    assert(result == 42 && guarded[0] == 123 && guarded[4] == 987);
}

static size_t check_small_expressions(void)
{
    static const char *const numbers[] = {
        "-4", "-3", "-2", "-1", "0", "1", "2", "3", "4",
    };
    int32_t scratch[3];
    size_t checks = 0;
    for (int x = -4; x <= 4; ++x) {
        for (int y = -4; y <= 4; ++y) {
            for (int z = -4; z <= 4; ++z) {
                const char *a = numbers[x + 4];
                const char *b = numbers[y + 4];
                const char *c = numbers[z + 4];
                const char *left[] = {a, b, "-", c, "*"};
                const char *right[] = {a, b, c, "*", "-"};
                const char *division[] = {a, b, c, "-", "/"};
                int32_t result = 42;

                assert(eval_rpn_checked(left, 5, scratch, 2, &result));
                assert(result == (x - y) * z);
                assert(eval_rpn_checked(right, 5, scratch, 3, &result));
                assert(result == x - y * z);
                result = 42;
                if (y == z) {
                    assert(!eval_rpn_checked(division, 5, scratch, 3, &result));
                    assert(result == 42);
                } else {
                    assert(eval_rpn_checked(division, 5, scratch, 3, &result));
                    assert(result == x / (y - z));
                }
                checks += 3;
            }
        }
    }
    return checks;
}

static void check_left_fold(void)
{
    enum { TERMS = 1000, TOKENS = 2 * TERMS - 1 };
    const char *tokens[TOKENS];
    tokens[0] = "1";
    for (size_t i = 1; i < TOKENS; i += 2) {
        tokens[i] = "1";
        tokens[i + 1] = "+";
    }

    int32_t guarded[] = {123, 0, 0, 987};
    int32_t result = 0;
    assert(eval_rpn_checked(tokens, TOKENS, guarded + 1, 2, &result));
    assert(result == TERMS && guarded[0] == 123 && guarded[3] == 987);
}

int main(void)
{
    int32_t scratch[3];
    int32_t result = 0;
    assert(eval_rpn_checked((const char *[]){"-2147483648"}, 1, scratch, 1, &result));
    assert(result == INT32_MIN);
    assert(eval_rpn_checked((const char *[]){"+2147483647"}, 1, scratch, 1, &result));
    assert(result == INT32_MAX);

    check_failure(NULL, 0, 3);
    check_failure((const char *[]){"7"}, 0, 3);
    check_failure((const char *[]){"7"}, 1, 0);
    check_failure((const char *[]){"7", NULL}, 2, 3);
    check_failure((const char *[]){""}, 1, 3);
    check_failure((const char *[]){" 3"}, 1, 3);
    check_failure((const char *[]){"1x"}, 1, 3);
    check_failure((const char *[]){"--2"}, 1, 3);
    check_failure((const char *[]){"2147483648"}, 1, 3);
    check_failure((const char *[]){"-2147483649"}, 1, 3);
    check_failure((const char *[]){"5", "+"}, 2, 3);
    check_failure((const char *[]){"5", "6"}, 2, 3);
    check_failure((const char *[]){"1", "2", "+"}, 3, 1);
    check_failure((const char *[]){"2147483647", "1", "+"}, 3, 3);
    check_failure((const char *[]){"-2147483648", "1", "-"}, 3, 3);
    check_failure((const char *[]){"-2147483648", "-1", "*"}, 3, 3);
    check_failure((const char *[]){"-2147483648", "-1", "/"}, 3, 3);
    assert(!eval_rpn_checked((const char *[]){"7"}, 1, NULL, 0, &result));
    assert(result == INT32_MAX);
    assert(!eval_rpn_checked((const char *[]){"7"}, 1, scratch, 3, NULL));

    check_left_fold();
    const size_t checks = check_small_expressions();
    assert(checks == 2187);
    printf("%zu checked RPN expression cases\n", checks);
    return 0;
}

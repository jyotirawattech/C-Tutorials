#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef bool (*ParenthesisVisitor)(const char *word, void *context);

typedef enum {
    PARENTHESIS_VISIT_INVALID,
    PARENTHESIS_VISIT_COMPLETE,
    PARENTHESIS_VISIT_STOPPED
} ParenthesisVisitResult;

enum { MAX_PARENTHESIS_PAIRS = 8, WORD_CAPACITY = 2 * MAX_PARENTHESIS_PAIRS + 1 };

static bool emit_words(int pairs, int opened, int closed, char *word,
                       ParenthesisVisitor visitor, void *context)
{
    /* The prefix always satisfies 0 <= closed <= opened <= pairs. */
    if (closed == pairs) {
        return visitor(word, context);
    }

    const int position = opened + closed;
    if (opened < pairs) {
        word[position] = '(';
        if (!emit_words(pairs, opened + 1, closed, word, visitor, context)) {
            return false;
        }
    }
    if (closed < opened) {
        word[position] = ')';
        return emit_words(pairs, opened, closed + 1, word, visitor, context);
    }
    return true;
}

/* The callback may read the word until it returns. Copy it to keep it. */
ParenthesisVisitResult visit_parentheses(int pairs, ParenthesisVisitor visitor,
                                         void *context)
{
    if (pairs < 0 || pairs > MAX_PARENTHESIS_PAIRS || visitor == NULL) {
        return PARENTHESIS_VISIT_INVALID;
    }

    char word[WORD_CAPACITY];
    word[2 * pairs] = '\0';
    return emit_words(pairs, 0, 0, word, visitor, context)
        ? PARENTHESIS_VISIT_COMPLETE
        : PARENTHESIS_VISIT_STOPPED;
}

/* Independent oracle: enumerate every bit pattern, then filter by balance. */
static bool decode_balanced_word(unsigned long mask, int length, char *word)
{
    int depth = 0;
    for (int position = 0; position < length; ++position) {
        const bool close = (mask & (1UL << (length - position - 1))) != 0;
        word[position] = close ? ')' : '(';
        depth += close ? -1 : 1;
        if (depth < 0) {
            return false;
        }
    }
    word[length] = '\0';
    return depth == 0;
}

typedef struct {
    int length;
    unsigned long next_mask;
    size_t delivered;
    size_t stop_after;
#ifdef UINTPTR_MAX
    uintptr_t buffer_address;
#endif
} Oracle;

static bool check_word(const char *word, void *context)
{
    Oracle *oracle = context;
    const unsigned long mask_limit = 1UL << oracle->length;
    char expected[WORD_CAPACITY];
    bool found = false;
    while (oracle->next_mask < mask_limit) {
        if (decode_balanced_word(oracle->next_mask++, oracle->length, expected)) {
            found = true;
            break;
        }
    }
    assert(found && strcmp(word, expected) == 0);
#ifdef UINTPTR_MAX
    const uintptr_t address = (uintptr_t)word;
    if (oracle->delivered == 0) {
        oracle->buffer_address = address;
    } else {
        assert(address == oracle->buffer_address);
    }
#endif
    ++oracle->delivered;
    return oracle->stop_after == 0 || oracle->delivered < oracle->stop_after;
}

static bool stop_on_empty(const char *word, void *context)
{
    assert(context == NULL && word[0] == '\0');
    return false;
}

int main(void)
{
    const size_t counts[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430};
    size_t total = 0;
    for (int pairs = 0; pairs <= MAX_PARENTHESIS_PAIRS; ++pairs) {
        Oracle oracle = {.length = 2 * pairs};
        assert(visit_parentheses(pairs, check_word, &oracle) == PARENTHESIS_VISIT_COMPLETE);
        assert(oracle.delivered == counts[pairs]);
        total += oracle.delivered;
    }

    Oracle first_five = {.length = 16, .stop_after = 5};
    assert(visit_parentheses(8, check_word, &first_five) == PARENTHESIS_VISIT_STOPPED);
    assert(first_five.delivered == 5);

    Oracle stop_at_last = {.length = 6, .stop_after = 5};
    assert(visit_parentheses(3, check_word, &stop_at_last) == PARENTHESIS_VISIT_STOPPED);
    assert(stop_at_last.delivered == 5);
    assert(visit_parentheses(0, stop_on_empty, NULL) == PARENTHESIS_VISIT_STOPPED);

    Oracle invalid = {0};
    assert(visit_parentheses(-1, check_word, &invalid) == PARENTHESIS_VISIT_INVALID);
    assert(visit_parentheses(9, check_word, &invalid) == PARENTHESIS_VISIT_INVALID);
    assert(visit_parentheses(INT_MAX, check_word, &invalid) == PARENTHESIS_VISIT_INVALID);
    assert(visit_parentheses(1, NULL, NULL) == PARENTHESIS_VISIT_INVALID);
    assert(invalid.delivered == 0);

    assert(total == 2056);
    printf("Parenthesis visitor checks passed: %zu exhaustive oracle words and early-stop checks\n",
           total);
    return 0;
}

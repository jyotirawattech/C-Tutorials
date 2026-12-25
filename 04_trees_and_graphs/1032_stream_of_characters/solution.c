#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ALPHABET_SIZE = 26, ASCII_A = 0x61, ASCII_Z = 0x7a };

typedef struct {
    size_t next[ALPHABET_SIZE];
    bool matches;
} StreamNode;

typedef struct {
    StreamNode *nodes;
    size_t state;
} StreamAutomaton;

typedef struct {
    size_t state;
    size_t failure;
} BuildStep;

void stream_automaton_destroy(StreamAutomaton *automaton)
{
    if (automaton == NULL) {
        return;
    }
    free(automaton->nodes);
    *automaton = (StreamAutomaton){0};
}

/* The fallback row has already been completed because it is shallower. */
static void complete_transitions(StreamNode *nodes, BuildStep *queue)
{
    size_t tail = 0;
    for (size_t letter = 0; letter < ALPHABET_SIZE; ++letter) {
        const size_t child = nodes[0].next[letter];
        if (child != 0) {
            queue[tail++] = (BuildStep){child, 0};
        }
    }

    for (size_t head = 0; head < tail; ++head) {
        const BuildStep step = queue[head];
        StreamNode *node = &nodes[step.state];
        const StreamNode *fallback = &nodes[step.failure];
        for (size_t letter = 0; letter < ALPHABET_SIZE; ++letter) {
            const size_t child = node->next[letter];
            const size_t suffix = fallback->next[letter];
            if (child == 0) {
                node->next[letter] = suffix;
            } else {
                nodes[child].matches = nodes[child].matches || nodes[suffix].matches;
                queue[tail++] = (BuildStep){child, suffix};
            }
        }
    }
}

static bool stream_automaton_build_with_allocator(
    StreamAutomaton *out, const char *const *words, size_t count,
    void *(*allocate)(size_t))
{
    if (out == NULL || (words == NULL && count != 0) ||
        count > SIZE_MAX / sizeof(*words)) {
        return false;
    }

    /* At most one new state per dictionary byte, plus the root. */
    size_t capacity = 1;
    const size_t max_nodes = SIZE_MAX / sizeof(StreamNode);
    for (size_t i = 0; i < count; ++i) {
        if (words[i] == NULL || words[i][0] == '\0') {
            return false;
        }
        for (const unsigned char *ch = (const unsigned char *)words[i];
             *ch != '\0'; ++ch) {
            if (*ch < ASCII_A || *ch > ASCII_Z || capacity == max_nodes) {
                return false;
            }
            ++capacity;
        }
    }

    StreamNode *nodes = allocate(capacity * sizeof(*nodes));
    if (nodes == NULL) {
        return false;
    }
    memset(nodes, 0, capacity * sizeof(*nodes));

    size_t used = 1;
    for (size_t i = 0; i < count; ++i) {
        size_t state = 0;
        for (const unsigned char *ch = (const unsigned char *)words[i];
             *ch != '\0'; ++ch) {
            size_t *edge = &nodes[state].next[*ch - ASCII_A];
            if (*edge == 0) {
                *edge = used++;
            }
            state = *edge;
        }
        nodes[state].matches = true;
    }

    if (used > 1) {
        const size_t queue_length = used - 1;
        if (queue_length > SIZE_MAX / sizeof(BuildStep)) {
            free(nodes);
            return false;
        }
        BuildStep *queue = allocate(queue_length * sizeof(*queue));
        if (queue == NULL) {
            free(nodes);
            return false;
        }
        complete_transitions(nodes, queue);
        free(queue);
    }

    stream_automaton_destroy(out);
    *out = (StreamAutomaton){.nodes = nodes};
    return true;
}

/* Start with a zero-initialized output. A failed rebuild keeps the old state. */
bool stream_automaton_build(StreamAutomaton *out, const char *const *words,
                           size_t count)
{
    return stream_automaton_build_with_allocator(out, words, count, malloc);
}

/* A rejected query keeps the current state and leaves matched untouched. */
bool stream_automaton_query(StreamAutomaton *automaton, unsigned char letter,
                           bool *matched)
{
    if (automaton == NULL || automaton->nodes == NULL || matched == NULL ||
        letter < ASCII_A || letter > ASCII_Z) {
        return false;
    }

    const size_t state = automaton->nodes[automaton->state].next[letter - ASCII_A];
    automaton->state = state;
    *matched = automaton->nodes[state].matches;
    return true;
}

/* The test oracle compares each dictionary word to the literal stream suffix. */
static bool direct_suffix(const char *const *words, size_t count,
                          const unsigned char *stream, size_t length)
{
    for (size_t i = 0; i < count; ++i) {
        const size_t word_length = strlen(words[i]);
        if (word_length <= length &&
            memcmp(stream + length - word_length, words[i], word_length) == 0) {
            return true;
        }
    }
    return false;
}

static size_t check_exhaustive_streams(void)
{
    const char *const pool[] = {"a", "ba", "ab", "bb", "abab"};
    enum { POOL_SIZE = sizeof(pool) / sizeof(*pool), MAX_STREAM = 7 };
    size_t queries = 0;
    for (unsigned int dictionary = 0; dictionary < (1u << POOL_SIZE); ++dictionary) {
        const char *words[POOL_SIZE];
        size_t count = 0;
        for (size_t i = 0; i < POOL_SIZE; ++i) {
            if ((dictionary & (1u << i)) != 0) {
                words[count++] = pool[i];
            }
        }
        for (size_t len = 0; len <= MAX_STREAM; ++len) {
            for (unsigned int pattern = 0; pattern < (1u << len); ++pattern) {
                StreamAutomaton automaton = {0};
                assert(stream_automaton_build(&automaton, words, count));
                unsigned char stream[MAX_STREAM];
                for (size_t i = 0; i < len; ++i) {
                    stream[i] = (pattern & (1u << i)) != 0 ? 'b' : 'a';
                    bool matched = false;
                    assert(stream_automaton_query(&automaton, stream[i], &matched));
                    assert(matched == direct_suffix(words, count, stream, i + 1));
                    ++queries;
                }
                stream_automaton_destroy(&automaton);
            }
        }
    }
    return queries;
}

static size_t allocation_calls;
static size_t fail_at;
static size_t requested[2];

static void *test_allocator(size_t bytes)
{
    assert(allocation_calls < sizeof(requested) / sizeof(*requested));
    requested[allocation_calls++] = bytes;
    return allocation_calls == fail_at ? NULL : malloc(bytes);
}

static void check_validation_and_rebuild(void)
{
    const char *const initial[] = {"ab"};
    const char *const replacement[] = {"aaa", "aaa"};
    const char *const bad_empty[] = {""};
    const char *const bad_upper[] = {"aZ"};
    const char *const bad_null[] = {NULL};
    StreamAutomaton automaton = {0};
    bool matched = true;
    assert(!stream_automaton_query(&automaton, 'a', &matched) && matched);
    assert(!stream_automaton_query(NULL, 'a', &matched) && matched);
    assert(!stream_automaton_build(NULL, initial, 1));
    assert(stream_automaton_build(&automaton, initial, 1));
    assert(stream_automaton_query(&automaton, 'a', &matched) && !matched);
    StreamNode *const old_nodes = automaton.nodes;
    const size_t old_state = automaton.state;
    assert(!stream_automaton_query(&automaton, 'A', &matched) && !matched);
    assert(!stream_automaton_query(&automaton, 0xff, &matched) && !matched);
    assert(!stream_automaton_query(&automaton, 'b', NULL));
    assert(!stream_automaton_build(&automaton, NULL, 1));
    assert(!stream_automaton_build(&automaton, bad_empty, 1));
    assert(!stream_automaton_build(&automaton, bad_upper, 1));
    assert(!stream_automaton_build(&automaton, bad_null, 1));
    if (sizeof(*initial) > 1) {
        assert(!stream_automaton_build(&automaton, initial,
                                       SIZE_MAX / sizeof(*initial) + 1));
    }
    for (size_t attempt = 1; attempt <= 2; ++attempt) {
        allocation_calls = 0;
        fail_at = attempt;
        assert(!stream_automaton_build_with_allocator(&automaton, replacement, 2,
                                                      test_allocator));
        assert(allocation_calls == attempt);
        assert(automaton.nodes == old_nodes && automaton.state == old_state);
    }
    assert(automaton.nodes == old_nodes && automaton.state == old_state);
    assert(stream_automaton_query(&automaton, 'b', &matched) && matched);

    allocation_calls = 0;
    fail_at = 0;
    assert(stream_automaton_build_with_allocator(&automaton, replacement, 2,
                                                  test_allocator));
    assert(allocation_calls == 2 && requested[0] == 7 * sizeof(StreamNode));
    assert(requested[1] == 3 * sizeof(BuildStep)); /* Duplicates share states. */
    assert(automaton.state == 0);
    for (size_t i = 0; i < 3; ++i) {
        assert(stream_automaton_query(&automaton, 'a', &matched));
        assert(matched == (i == 2));
    }

    allocation_calls = 0;
    assert(stream_automaton_build_with_allocator(&automaton, NULL, 0, test_allocator));
    assert(allocation_calls == 1 && requested[0] == sizeof(StreamNode));
    assert(stream_automaton_query(&automaton, 'a', &matched) && !matched);
    stream_automaton_destroy(&automaton);
    stream_automaton_destroy(&automaton);
    stream_automaton_destroy(NULL);
    assert(automaton.nodes == NULL && automaton.state == 0);
}

static void check_failure_suffix_and_long_stream(void)
{
    const char *const words[] = {"he", "sher"};
    StreamAutomaton automaton = {0};
    bool matched = false;
    assert(stream_automaton_build(&automaton, words, 2));
    assert(stream_automaton_query(&automaton, 's', &matched) && !matched);
    assert(stream_automaton_query(&automaton, 'h', &matched) && !matched);
    assert(stream_automaton_query(&automaton, 'e', &matched) && matched);
    assert(stream_automaton_query(&automaton, 'r', &matched) && matched);
    assert(stream_automaton_query(&automaton, 'z', &matched) && !matched);

    const char *const run[] = {"aaaaaaaaaaaaaaaaaaaa"};
    assert(stream_automaton_build(&automaton, run, 1));
    for (size_t i = 0; i < 50000; ++i) {
        assert(stream_automaton_query(&automaton, 'a', &matched));
        assert(matched == (i >= 19));
    }
    stream_automaton_destroy(&automaton);
}

int main(void)
{
    check_validation_and_rebuild();
    check_failure_suffix_and_long_stream();
    const size_t queries = check_exhaustive_streams();
    assert(queries == 49216);
    printf("Stream automaton tests passed: %zu exhaustive suffix queries and allocation checks\n",
           queries);
    return 0;
}

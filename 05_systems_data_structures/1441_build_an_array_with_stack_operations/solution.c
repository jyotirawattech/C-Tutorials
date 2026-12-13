#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef enum {
    PUSH,
    POP,
} Operation;

typedef struct {
    const uint32_t *target;
    size_t count;
    size_t kept;
    uint32_t value;
    bool pop_pending;
} OperationStream;

/* The target remains readable and unchanged while the iterator borrows it.
 * It may be NULL only when count is zero. Failure leaves stream unchanged.
 */
static bool operation_stream_init(OperationStream *stream, const uint32_t *target,
                                  size_t count, uint32_t limit)
{
    if (stream == NULL || (target == NULL && count != 0) || count > limit) {
        return false;
    }

    uint32_t previous = 0;
    for (size_t i = 0; i < count; ++i) {
        if (target[i] <= previous || target[i] > limit) {
            return false;
        }
        previous = target[i];
    }

    *stream = (OperationStream){.target = target, .count = count};
    return true;
}

/* stream is initialized and operation points to a separate result slot.
 * A false return leaves the result and iterator unchanged.
 */
static bool operation_stream_next(OperationStream *stream, Operation *operation)
{
    if (stream == NULL || operation == NULL) {
        return false;
    }
    if (stream->pop_pending) {
        stream->pop_pending = false;
        *operation = POP;
        return true;
    }
    if (stream->kept == stream->count) {
        return false;
    }

    /* The next target is greater than value while there are items left. */
    ++stream->value;
    if (stream->value == stream->target[stream->kept]) {
        ++stream->kept;
    } else {
        stream->pop_pending = true;
    }
    *operation = PUSH;
    return true;
}

static void check_small_targets(void)
{
    enum { LIMIT = 8 };
    for (unsigned mask = 0; mask < (1U << LIMIT); ++mask) {
        uint32_t target[LIMIT];
        size_t count = 0;
        for (uint32_t value = 1; value <= LIMIT; ++value) {
            if ((mask & (1U << (value - 1))) != 0) {
                target[count++] = value;
            }
        }

        OperationStream stream;
        assert(operation_stream_init(&stream, target, count, LIMIT));
        uint32_t stack[LIMIT];
        size_t depth = 0;
        size_t pushes = 0;
        size_t pops = 0;
        Operation operation;
        while (operation_stream_next(&stream, &operation)) {
            if (operation == PUSH) {
                assert(pushes < LIMIT && depth < LIMIT);
                stack[depth++] = (uint32_t)++pushes;
            } else {
                assert(operation == POP && depth > 0);
                --depth;
                ++pops;
            }
        }

        const size_t highest = count == 0 ? 0 : target[count - 1];
        assert(pushes == highest && pops == highest - count);
        assert(depth == count);
        for (size_t i = 0; i < count; ++i) {
            assert(stack[i] == target[i]);
        }
        operation = POP;
        assert(!operation_stream_next(&stream, &operation) && operation == POP);
    }
}

int main(void)
{
    OperationStream stream;
    Operation operation = POP;
    assert(operation_stream_init(&stream, NULL, 0, 0));
    assert(!operation_stream_next(&stream, &operation) && operation == POP);

    const uint32_t sparse[] = {4, 1000};
    assert(operation_stream_init(&stream, sparse, 2, 1000));
    assert(operation_stream_next(&stream, &operation) && operation == PUSH);
    assert(!operation_stream_next(&stream, NULL));
    assert(!operation_stream_init(&stream, (const uint32_t[]){0}, 1, 3));
    assert(!operation_stream_init(&stream, (const uint32_t[]){3, 3}, 2, 3));
    assert(!operation_stream_init(&stream, (const uint32_t[]){3, 2}, 2, 3));
    assert(!operation_stream_init(&stream, (const uint32_t[]){4}, 1, 3));
    assert(!operation_stream_init(&stream, NULL, 1, 1));
    assert(!operation_stream_init(NULL, sparse, 2, 1000));
    assert(operation_stream_next(&stream, &operation) && operation == POP);

    size_t remaining = 0;
    while (operation_stream_next(&stream, &operation)) {
        assert(remaining < 1996);
        ++remaining;
    }
    assert(remaining == 1996);

    const uint32_t last[] = {UINT32_MAX};
    assert(operation_stream_init(&stream, last, 1, UINT32_MAX));
    /* Equivalent to pausing after all earlier values were pushed and popped. */
    stream.value = UINT32_MAX - 1;
    assert(operation_stream_next(&stream, &operation) && operation == PUSH);
    assert(!operation_stream_next(&stream, &operation) && operation == PUSH);
    assert(!operation_stream_next(NULL, &operation) && operation == PUSH);

    check_small_targets();
    puts("256 operation-stream target cases");
    return 0;
}

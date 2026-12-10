#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

struct Queue {
    int *storage;
    size_t capacity;
    size_t in_count;
    size_t out_start;
};

/* The caller owns the queue and its separate capacity-element buffer. */
bool queue_init(struct Queue *queue, int *storage, size_t capacity)
{
    if (queue == NULL || (capacity != 0 && storage == NULL)) {
        return false;
    }
    *queue = (struct Queue){storage, capacity, 0, capacity};
    return true;
}

bool queue_is_empty(const struct Queue *queue)
{
    return queue == NULL || (queue->in_count == 0 && queue->out_start == queue->capacity);
}

bool queue_enqueue(struct Queue *queue, int value)
{
    if (queue == NULL || queue->in_count == queue->out_start) {
        return false;
    }
    queue->storage[queue->in_count] = value;
    ++queue->in_count;
    return true;
}

/* A non-null output points to a writable int outside the queue and buffer. */
bool queue_peek(struct Queue *queue, int *value)
{
    if (value == NULL || queue_is_empty(queue)) {
        return false;
    }

    if (queue->out_start == queue->capacity) {
        while (queue->in_count != 0) {
            --queue->in_count;
            --queue->out_start;
            queue->storage[queue->out_start] = queue->storage[queue->in_count];
        }
    }

    *value = queue->storage[queue->out_start];
    return true;
}

bool queue_dequeue(struct Queue *queue, int *value)
{
    if (!queue_peek(queue, value)) {
        return false;
    }
    ++queue->out_start;
    return true;
}

static void check_operation_sequences(void)
{
    enum { MAX_CAPACITY = 4, STEPS = 8, PATTERNS = 6561 };
    size_t cases = 0;

    for (size_t capacity = 0; capacity <= MAX_CAPACITY; ++capacity) {
        for (size_t pattern = 0; pattern < PATTERNS; ++pattern) {
            int guarded[MAX_CAPACITY + 2] = {0};
            int expected[MAX_CAPACITY];
            struct Queue queue;
            size_t count = 0;
            size_t operations = pattern;
            guarded[0] = INT_MIN;
            guarded[capacity + 1] = INT_MAX;
            assert(queue_init(&queue, &guarded[1], capacity));

            for (size_t step = 0; step < STEPS; ++step) {
                size_t command = operations % 3;
                operations /= 3;

                if (command == 0) {
                    int item = step % 2 == 0 ? INT_MIN + (int)step : INT_MAX - (int)step;
                    bool pushed = queue_enqueue(&queue, item);
                    assert(pushed == (count < capacity));
                    if (pushed) {
                        expected[count] = item;
                        ++count;
                    }
                } else {
                    const int sentinel = 31;
                    int item = sentinel;
                    bool found = command == 1 ? queue_peek(&queue, &item)
                                              : queue_dequeue(&queue, &item);
                    assert(found == (count != 0));
                    assert(item == (found ? expected[0] : sentinel));
                    if (found && command == 2) {
                        --count;
                        for (size_t index = 0; index < count; ++index) {
                            expected[index] = expected[index + 1];
                        }
                    }
                }

                assert(queue_is_empty(&queue) == (count == 0));
                assert(queue.in_count <= queue.out_start && queue.out_start <= capacity);
                assert(queue.in_count + capacity - queue.out_start == count);
                assert(guarded[0] == INT_MIN && guarded[capacity + 1] == INT_MAX);
            }
            ++cases;
        }
    }

    assert(cases == 32805);
    printf("%zu shared-stack queue oracle sequences\n", cases);
}

static void check_argument_failures(void)
{
    struct Queue queue;
    int storage[1] = {7};
    int item = 9;

    assert(!queue_init(NULL, storage, 1));
    assert(queue_is_empty(NULL));
    assert(!queue_enqueue(NULL, 8));
    assert(!queue_peek(NULL, &item) && !queue_dequeue(NULL, &item));
    assert(item == 9);
    assert(queue_init(&queue, NULL, 0));
    assert(queue_is_empty(&queue) && !queue_enqueue(&queue, 8));
    assert(!queue_dequeue(&queue, &item) && item == 9);

    assert(queue_init(&queue, storage, 1));
    assert(queue_enqueue(&queue, INT_MAX));
    assert(!queue_init(&queue, NULL, 1));
    assert(!queue_peek(&queue, NULL) && !queue_dequeue(&queue, NULL));
    assert(queue.in_count == 1 && queue.out_start == 1);
    assert(!queue_enqueue(&queue, 8));
    assert(queue_dequeue(&queue, &item) && item == INT_MAX);
}

int main(void)
{
    check_operation_sequences();
    check_argument_failures();
    return 0;
}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static bool enqueue_if_fresh(unsigned char *state, size_t cell, size_t *queue,
                             size_t *tail) {
    if (state[cell] != 1) {
        return false;
    }
    state[cell] = 2;
    queue[(*tail)++] = cell;
    return true;
}

/* Grid, scratch and result must be disjoint. A nonempty grid has rows times
 * columns input cells and needs that many elements in each scratch array.
 * Invalid arguments leave scratch and result untouched. SIZE_MAX means
 * some fresh cells were unreachable. */
static bool rotting_oranges(const unsigned char *grid, size_t rows, size_t columns,
                            size_t *queue, size_t queue_capacity,
                            unsigned char *state, size_t state_capacity,
                            size_t *minutes) {
    if (minutes == NULL) {
        return false;
    }
    if (rows == 0 || columns == 0) {
        *minutes = 0;
        return true;
    }
    if (rows > SIZE_MAX / columns) {
        return false;
    }
    size_t count = rows * columns;
    if (count > SIZE_MAX / sizeof(*queue) || grid == NULL || queue == NULL ||
        state == NULL || queue_capacity < count || state_capacity < count) {
        return false;
    }

    size_t fresh = 0;
    for (size_t cell = 0; cell < count; ++cell) {
        if (grid[cell] > 2) {
            return false;
        }
        fresh += grid[cell] == 1;
    }
    if (fresh == 0) {
        *minutes = 0;
        return true;
    }

    size_t head = 0;
    size_t tail = 0;
    for (size_t cell = 0; cell < count; ++cell) {
        state[cell] = grid[cell];
        if (state[cell] == 2) {
            queue[tail++] = cell;
        }
    }

    size_t elapsed = 0;
    while (head < tail && fresh != 0) {
        /* Only cells already in the queue spread rot during this minute. */
        size_t layer_end = tail;
        while (head < layer_end) {
            size_t cell = queue[head++];
            size_t column = cell % columns;
            if (cell >= columns) {
                fresh -= enqueue_if_fresh(state, cell - columns, queue, &tail);
            }
            if (cell < count - columns) {
                fresh -= enqueue_if_fresh(state, cell + columns, queue, &tail);
            }
            if (column > 0) {
                fresh -= enqueue_if_fresh(state, cell - 1, queue, &tail);
            }
            if (column < columns - 1) {
                fresh -= enqueue_if_fresh(state, cell + 1, queue, &tail);
            }
        }
        ++elapsed;
    }
    *minutes = fresh == 0 ? elapsed : SIZE_MAX;
    return true;
}

static size_t minute_scan(const unsigned char *grid, size_t rows, size_t columns) {
    assert(rows <= 3 && columns <= 3);
    unsigned char current[3][3] = {{0}};
    for (size_t row = 0; row < rows; ++row) {
        for (size_t col = 0; col < columns; ++col) {
            current[row][col] = grid[row * columns + col];
        }
    }
    for (size_t minute = 0;; ++minute) {
        unsigned char next[3][3];
        memcpy(next, current, sizeof(next));
        bool fresh = false;
        bool changed = false;
        for (size_t row = 0; row < rows; ++row) {
            for (size_t col = 0; col < columns; ++col) {
                if (current[row][col] != 1) {
                    continue;
                }
                fresh = true;
                if ((row > 0 && current[row - 1][col] == 2) ||
                    (row + 1 < rows && current[row + 1][col] == 2) ||
                    (col > 0 && current[row][col - 1] == 2) ||
                    (col + 1 < columns && current[row][col + 1] == 2)) {
                    next[row][col] = 2;
                    changed = true;
                }
            }
        }
        if (!fresh) {
            return minute;
        }
        if (!changed) {
            return SIZE_MAX;
        }
        memcpy(current, next, sizeof(current));
    }
}

static void test_small_rectangles(void) {
    for (size_t rows = 1; rows <= 3; ++rows) {
        for (size_t columns = 1; columns <= 3; ++columns) {
            size_t count = rows * columns;
            size_t scenarios = 1;
            for (size_t cell = 0; cell < count; ++cell) {
                scenarios *= 3;
            }
            for (size_t scenario = 0; scenario < scenarios; ++scenario) {
                unsigned char grid[9];
                size_t code = scenario;
                for (size_t cell = 0; cell < count; ++cell) {
                    grid[cell] = (unsigned char)(code % 3);
                    code /= 3;
                }
                unsigned char before[9];
                memcpy(before, grid, count);
                unsigned char state[9];
                size_t queue[9], minutes;
                assert(rotting_oranges(grid, rows, columns, queue, count, state,
                                       count, &minutes));
                assert(memcmp(grid, before, count) == 0);
                assert(minutes == minute_scan(grid, rows, columns));
            }
        }
    }
}

static void test_large_rectangle_and_corridor(void) {
    unsigned char grid[12 * 11], state[12 * 11];
    size_t queue[12 * 11], minutes;
    memset(grid, 1, sizeof(grid));
    grid[0] = 2;
    assert(rotting_oranges(grid, 12, 11, queue, 132, state, 132, &minutes));
    assert(minutes == 21 && grid[0] == 2);
    for (size_t cell = 1; cell < sizeof(grid); ++cell) {
        assert(grid[cell] == 1 && state[cell] == 2);
    }
    assert(rotting_oranges(grid, 1, 10, queue, 10, state, 10, &minutes));
    assert(minutes == 9);
}

static void test_argument_refusals(void) {
    const unsigned char valid[] = {2, 1};
    const unsigned char invalid[] = {2, 3};
    size_t queue[] = {17, 18};
    unsigned char state[] = {19, 20};
    size_t minutes = 21;
    assert(!rotting_oranges(invalid, 1, 2, queue, 2, state, 2, &minutes));
    assert(!rotting_oranges(valid, 1, 2, queue, 1, state, 2, &minutes));
    assert(!rotting_oranges(valid, 1, 2, queue, 2, state, 1, &minutes));
    assert(!rotting_oranges(NULL, 1, 2, queue, 2, state, 2, &minutes));
    assert(!rotting_oranges(valid, 1, 2, NULL, 2, state, 2, &minutes));
    assert(!rotting_oranges(valid, 1, 2, queue, 2, NULL, 2, &minutes));
    assert(!rotting_oranges(valid, 1, 2, queue, 2, state, 2, NULL));
    assert(!rotting_oranges(valid, SIZE_MAX, 2, queue, 2, state, 2, &minutes));
    if (sizeof(*queue) > 1) {
        assert(!rotting_oranges(valid, 1, SIZE_MAX, queue, SIZE_MAX, state,
                               SIZE_MAX, &minutes));
    }
    assert(queue[0] == 17 && queue[1] == 18);
    assert(state[0] == 19 && state[1] == 20 && minutes == 21);
    assert(rotting_oranges(NULL, 0, SIZE_MAX, NULL, 0, NULL, 0, &minutes));
    assert(minutes == 0);
}

int main(void) {
    test_small_rectangles();
    test_large_rectangle_and_corridor();
    test_argument_refusals();
    puts("Rotting oranges frontier tests passed.");
    return 0;
}

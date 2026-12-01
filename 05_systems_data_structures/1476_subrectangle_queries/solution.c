#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct Rectangle {
    int *cells;
    size_t rows;
    size_t cols;
};

/* The caller supplies a live contiguous array of at least rows * cols ints. */
static bool rectangle_valid(struct Rectangle grid)
{
    return grid.cells != NULL && grid.rows != 0 && grid.cols != 0 &&
           grid.rows <= (SIZE_MAX / sizeof *grid.cells) / grid.cols;
}

/* Validate the whole inclusive range before writing any cells. */
bool rectangle_update(struct Rectangle grid, size_t top, size_t left,
                      size_t bottom, size_t right, int value)
{
    if (!rectangle_valid(grid) || top > bottom || left > right ||
        bottom >= grid.rows || right >= grid.cols) {
        return false;
    }

    for (size_t row = top; row <= bottom; ++row) {
        int *line = grid.cells + row * grid.cols;
        for (size_t col = left; col <= right; ++col) {
            line[col] = value;
        }
    }
    return true;
}

bool rectangle_get(struct Rectangle grid, size_t row, size_t col, int *value)
{
    if (!rectangle_valid(grid) || row >= grid.rows || col >= grid.cols ||
        value == NULL) {
        return false;
    }

    *value = grid.cells[row * grid.cols + col];
    return true;
}

struct Update {
    size_t top, left, bottom, right;
    int value;
};

static int replay_lookup(const struct Update *log, size_t count,
                         size_t row, size_t col, int initial)
{
    for (size_t i = 0; i < count; ++i) {
        struct Update update = log[i];
        if (update.top <= row && row <= update.bottom &&
            update.left <= col && col <= update.right) {
            initial = update.value;
        }
    }
    return initial;
}

static void check_update_sequence(void)
{
    enum { rows = 3, cols = 4, updates = 600 };
    int initial[rows * cols];
    int cells[rows * cols];
    struct Update log[updates];
    struct Rectangle grid = {cells, rows, cols};

    for (size_t i = 0; i < rows * cols; ++i) {
        cells[i] = initial[i] = (int)i;
    }

    for (size_t i = 0; i < updates; ++i) {
        size_t top = i % rows;
        size_t left = (i / rows) % cols;
        size_t bottom = top + (i / (rows * cols)) % (rows - top);
        size_t right = left + (i / 7) % (cols - left);
        int value = -(int)i - 1;
        log[i] = (struct Update){top, left, bottom, right, value};
        assert(rectangle_update(grid, top, left, bottom, right, value));

        for (size_t row = 0; row < rows; ++row) {
            for (size_t col = 0; col < cols; ++col) {
                int actual = 0;
                int expected = replay_lookup(log, i + 1, row, col,
                                             initial[row * cols + col]);
                assert(rectangle_get(grid, row, col, &actual));
                assert(actual == expected);
            }
        }
    }

    printf("%d rectangle replay checks\n", updates * rows * cols);
}

int main(void)
{
    int cells[] = {1, 2, 3, 4, 5, 6};
    struct Rectangle grid = {cells, 2, 3};
    int value = 0;
    assert(rectangle_get(grid, 1, 2, &value) && value == 6);
    assert(rectangle_update(grid, 0, 0, 1, 1, 7));
    assert(rectangle_update(grid, 1, 1, 1, 2, -9));
    assert(rectangle_get(grid, 1, 1, &value) && value == -9);
    assert(rectangle_get(grid, 0, 1, &value) && value == 7);
    assert(rectangle_get(grid, 0, 2, &value) && value == 3);

    assert(!rectangle_update(grid, 1, 0, 0, 2, 0));
    assert(!rectangle_update(grid, 0, 2, 1, 1, 0));
    assert(!rectangle_update(grid, 0, 0, 2, 1, 0));
    assert(!rectangle_update(grid, 0, 0, 1, SIZE_MAX, 0));
    assert(!rectangle_update((struct Rectangle){cells, SIZE_MAX, 2},
                             0, 0, 0, 0, 0));
    assert(!rectangle_update((struct Rectangle){cells, 2, 0},
                             0, 0, 0, 0, 0));
    assert(!rectangle_update((struct Rectangle){NULL, 2, 3},
                             0, 0, 0, 0, 0));
    assert(cells[0] == 7 && cells[1] == 7 && cells[2] == 3);
    assert(cells[3] == 7 && cells[4] == -9 && cells[5] == -9);

    value = 123;
    assert(!rectangle_get(grid, 2, 0, &value) && value == 123);
    assert(!rectangle_get(grid, 0, 3, &value) && value == 123);
    assert(!rectangle_get((struct Rectangle){cells, SIZE_MAX, 2},
                          0, 0, &value) && value == 123);
    assert(!rectangle_get(grid, 0, 0, NULL));

    check_update_sequence();
    return 0;
}

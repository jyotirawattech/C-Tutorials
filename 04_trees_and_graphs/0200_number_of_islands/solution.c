#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t find_root(size_t *parent, size_t label)
{
    while (label != parent[label]) {
        parent[label] = parent[parent[label]];
        label = parent[label];
    }
    return label;
}

static bool join(size_t *parent, size_t *sizes, size_t first, size_t second)
{
    first = find_root(parent, first);
    second = find_root(parent, second);
    if (first == second) {
        return false;
    }
    if (sizes[first] < sizes[second]) {
        const size_t smaller = first;
        first = second;
        second = smaller;
    }
    parent[second] = first;
    sizes[first] += sizes[second];
    return true;
}

static bool count_islands_with_allocator(const char *grid, size_t rows, size_t cols,
                                         size_t *result, void *(*allocate)(size_t))
{
    if (result == NULL) {
        return false;
    }
    if (rows == 0 || cols == 0) {
        *result = 0;
        return true;
    }
    if (grid == NULL || rows > SIZE_MAX / cols || cols > (SIZE_MAX - 3) / 7) {
        return false;
    }
    const size_t nodes = 2 * cols + 1;
    const size_t slots = cols + 3 * nodes;
    if (slots > SIZE_MAX / sizeof(size_t)) {
        return false;
    }
    size_t *labels = allocate(slots * sizeof(*labels));
    if (labels == NULL) {
        return false;
    }
    size_t *parent = labels + cols;
    size_t *sizes = parent + nodes;
    size_t *compact = sizes + nodes;
    memset(labels, 0, cols * sizeof(*labels));

    size_t components = 0;
    size_t active = 0;
    for (size_t row = 0; row < rows; ++row) {
        const char *cells = grid + row * cols;
        for (size_t label = 1; label <= active; ++label) {
            parent[label] = label;
            sizes[label] = 1;
        }
        size_t used = active;
        for (size_t col = 0; col < cols; ++col) {
            if (cells[col] == '0') {
                labels[col] = 0;
                continue;
            }
            if (cells[col] != '1') {
                free(labels);
                return false;
            }

            const size_t above = labels[col];
            const size_t left = col == 0 ? 0 : labels[col - 1];
            const size_t label = ++used;
            parent[label] = label;
            sizes[label] = 1;
            labels[col] = label;
            ++components;

            if (above != 0 && join(parent, sizes, label, above)) {
                --components;
            }
            if (left != 0 && join(parent, sizes, label, left)) {
                --components;
            }
        }

        /* Keep labels only for components that reach this row. */
        memset(compact, 0, (used + 1) * sizeof(*compact));
        active = 0;
        for (size_t col = 0; col < cols; ++col) {
            if (labels[col] != 0) {
                const size_t root = find_root(parent, labels[col]);
                if (compact[root] == 0) {
                    compact[root] = ++active;
                }
                labels[col] = compact[root];
            }
        }
    }

    free(labels);
    *result = components;
    return true;
}

/* grid holds rows * cols readable bytes. On success, set a separate result.
 * Empty shapes accept NULL. On failure, leave the caller's result unchanged.
 */
bool count_islands(const char *grid, size_t rows, size_t cols, size_t *result)
{
    return count_islands_with_allocator(grid, rows, cols, result, malloc);
}

enum { SMALL_GRID_LIMIT = 12 };

static void enqueue_land(const char *grid, size_t cell, bool *seen,
                         size_t *queue, size_t *tail)
{
    if (grid[cell] == '1' && !seen[cell]) {
        seen[cell] = true;
        queue[(*tail)++] = cell;
    }
}

static size_t small_grid_bfs(const char *grid, size_t rows, size_t cols)
{
    bool seen[SMALL_GRID_LIMIT] = {false};
    size_t queue[SMALL_GRID_LIMIT];
    const size_t area = rows * cols;
    size_t result = 0;
    for (size_t cell = 0; cell < area; ++cell) {
        if (grid[cell] == '0' || seen[cell]) {
            continue;
        }
        ++result;
        size_t tail = 0;
        enqueue_land(grid, cell, seen, queue, &tail);
        for (size_t head = 0; head < tail; ++head) {
            const size_t current = queue[head];
            const size_t col = current % cols;
            if (col > 0) {
                enqueue_land(grid, current - 1, seen, queue, &tail);
            }
            if (col + 1 < cols) {
                enqueue_land(grid, current + 1, seen, queue, &tail);
            }
            if (current >= cols) {
                enqueue_land(grid, current - cols, seen, queue, &tail);
            }
            if (current + cols < area) {
                enqueue_land(grid, current + cols, seen, queue, &tail);
            }
        }
    }
    return result;
}

static size_t check_small_grids(void)
{
    size_t cases = 0;
    for (size_t rows = 1; rows <= 4; ++rows) {
        for (size_t cols = 1; cols <= 4; ++cols) {
            const size_t area = rows * cols;
            if (area > SMALL_GRID_LIMIT) {
                continue;
            }
            const unsigned int arrangements = 1u << area;
            for (unsigned int mask = 0; mask < arrangements; ++mask) {
                char grid[SMALL_GRID_LIMIT];
                for (size_t cell = 0; cell < area; ++cell) {
                    grid[cell] = (mask & (1u << cell)) != 0 ? '1' : '0';
                }
                const size_t expected = small_grid_bfs(grid, rows, cols);
                size_t actual;
                assert(count_islands(grid, rows, cols, &actual));
                assert(actual == expected);
                for (size_t cell = 0; cell < area; ++cell) {
                    assert(grid[cell] == ((mask & (1u << cell)) != 0 ? '1' : '0'));
                }
                ++cases;
            }
        }
    }
    return cases;
}

static size_t requested_bytes;

static void *decline_allocation(size_t bytes)
{
    requested_bytes = bytes;
    return NULL;
}

int main(void)
{
    size_t result;
    const char bridge[] = "101" "111";
    assert(count_islands(bridge, 2, 3, &result) && result == 1);
    const char enclosed_cycle[] = "111" "101" "111";
    assert(count_islands(enclosed_cycle, 3, 3, &result) && result == 1);

    enum { TALL = 5000 };
    char tall[TALL];
    for (size_t row = 0; row < TALL; ++row) {
        tall[row] = row % 2 == 0 ? '1' : '0';
    }
    assert(count_islands(tall, TALL, 1, &result) && result == TALL / 2);
    memset(tall, '1', sizeof(tall));
    assert(count_islands(tall, TALL, 1, &result) && result == 1);

    result = 42;
    assert(!count_islands("110x", 2, 2, &result));
    assert(!count_islands(NULL, 1, 1, &result));
    assert(!count_islands("1", 1, 1, NULL));
    assert(!count_islands("1", 2, SIZE_MAX, &result));
    assert(!count_islands("1", 1, SIZE_MAX, &result));
    assert(result == 42);
    assert(!count_islands_with_allocator(bridge, 2, 3, &result, decline_allocation));
    assert(result == 42 && requested_bytes == 24 * sizeof(size_t));

    requested_bytes = 0;
    assert(count_islands_with_allocator(NULL, 0, 5, &result, decline_allocation));
    assert(result == 0 && requested_bytes == 0);
    assert(count_islands(NULL, 5, 0, &result) && result == 0);

    const size_t cases = check_small_grids();
    assert(cases == 9418);
    printf("Island frontier tests passed: %zu exhaustive grids, row bridges and allocation failure\n", cases);
    return 0;
}

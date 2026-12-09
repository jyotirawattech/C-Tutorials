#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

struct Node {
    int value;
    struct Node *next;
};

/* Relinks a finite, acyclic list of caller-owned writable nodes. */
struct Node *insertion_sort_list(struct Node *head)
{
    if (head == NULL) {
        return NULL;
    }

    struct Node dummy = {0, head};
    struct Node *tail = head;

    while (tail->next != NULL) {
        struct Node *node = tail->next;

        if (tail->value <= node->value) {
            tail = node;
            continue;
        }

        struct Node *before = &dummy;
        /* The larger key at tail guarantees a stopping point. */
        while (before->next->value <= node->value) {
            before = before->next;
        }
        tail->next = node->next;
        node->next = before->next;
        before->next = node;
    }

    return dummy.next;
}

static void check_short_lists(void)
{
    enum { MAX_COUNT = 8 };
    const int keys[] = {INT_MIN, 0, INT_MAX};
    size_t cases = 0;

    for (size_t count = 0, patterns = 1; count <= MAX_COUNT; ++count, patterns *= 3) {
        for (size_t pattern = 0; pattern < patterns; ++pattern) {
            struct Node nodes[MAX_COUNT];
            int original[MAX_COUNT];
            bool used[MAX_COUNT] = {false};
            size_t digits = pattern;

            for (size_t index = 0; index < count; ++index) {
                original[index] = keys[digits % 3];
                digits /= 3;
                nodes[index] = (struct Node){
                    original[index], index + 1 < count ? &nodes[index + 1] : NULL
                };
            }

            struct Node *cursor = insertion_sort_list(count == 0 ? NULL : nodes);
            for (size_t rank = 0; rank < count; ++rank) {
                size_t expected = count;
                for (size_t index = 0; index < count; ++index) {
                    if (!used[index] &&
                        (expected == count || original[index] < original[expected])) {
                        expected = index;
                    }
                }
                assert(expected < count && cursor == &nodes[expected]);
                assert(cursor->value == original[expected]);
                used[expected] = true;
                cursor = cursor->next;
            }
            assert(cursor == NULL);
            ++cases;
        }
    }

    assert(cases == 9841);
    printf("%zu stable list oracle cases\n", cases);
}

static void check_already_sorted_list(void)
{
    enum { COUNT = 1024 };
    struct Node nodes[COUNT];

    for (size_t index = 0; index < COUNT; ++index) {
        nodes[index] = (struct Node){(int)index, index + 1 < COUNT ? &nodes[index + 1] : NULL};
    }
    assert(insertion_sort_list(nodes) == nodes);
    for (size_t index = 0; index < COUNT; ++index) {
        assert(nodes[index].value == (int)index);
        assert(nodes[index].next == (index + 1 < COUNT ? &nodes[index + 1] : NULL));
    }
}

int main(void)
{
    check_short_lists();
    check_already_sorted_list();
    return 0;
}

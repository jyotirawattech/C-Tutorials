#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *kept;
    Node *duplicates;
} ListPartition;

/* head is a sorted acyclic chain of writable, caller-owned nodes.
 * The two output chains borrow those nodes in their original order.
 */
static ListPartition split_duplicates(Node *head)
{
    ListPartition result = {.kept = head};
    if (head == NULL) {
        return result;
    }

    Node *kept_tail = head;
    Node **duplicate_end = &result.duplicates;
    for (Node *node = head->next; node != NULL;) {
        Node *next = node->next;
        if (node->value == kept_tail->value) {
            *duplicate_end = node;
            duplicate_end = &node->next;
        } else {
            kept_tail->next = node;
            kept_tail = node;
        }
        node = next;
    }

    kept_tail->next = NULL;
    *duplicate_end = NULL;
    return result;
}

static void check_example(void)
{
    Node nodes[] = {{-1, NULL}, {-1, NULL}, {-1, NULL},
                    { 4, NULL}, { 4, NULL}, { 9, NULL}};
    for (size_t i = 0; i < 5; ++i) {
        nodes[i].next = &nodes[i + 1];
    }

    ListPartition result = split_duplicates(nodes);
    assert(result.kept == &nodes[0]);
    assert(nodes[0].next == &nodes[3]);
    assert(nodes[3].next == &nodes[5]);
    assert(nodes[5].next == NULL);
    assert(result.duplicates == &nodes[1]);
    assert(nodes[1].next == &nodes[2]);
    assert(nodes[2].next == &nodes[4]);
    assert(nodes[4].next == NULL);
}

static void check_small_sorted_lists(void)
{
    enum { GROUPS = 5, MAX_REPEATS = 4, CASES = 3125 };
    for (unsigned pattern = 0; pattern < CASES; ++pattern) {
        Node nodes[GROUPS * MAX_REPEATS];
        int values[GROUPS * MAX_REPEATS];
        size_t length = 0;
        unsigned digits = pattern;
        for (int value = -2; value <= 2; ++value) {
            unsigned repeats = digits % (MAX_REPEATS + 1);
            digits /= MAX_REPEATS + 1;
            for (unsigned i = 0; i < repeats; ++i) {
                values[length++] = value;
            }
        }
        for (size_t i = 0; i < length; ++i) {
            nodes[i] = (Node){values[i], i + 1 < length ? &nodes[i + 1] : NULL};
        }

        ListPartition part = split_duplicates(length == 0 ? NULL : nodes);
        Node *kept = part.kept;
        Node *duplicates = part.duplicates;
        for (size_t i = 0; i < length; ++i) {
            assert(nodes[i].value == values[i]);
            const bool duplicate = i != 0 && values[i - 1] == values[i];
            Node **expected_chain = duplicate ? &duplicates : &kept;
            assert(*expected_chain == &nodes[i]);
            *expected_chain = nodes[i].next;
        }
        assert(kept == NULL && duplicates == NULL);
    }
}

int main(void)
{
    check_example();
    check_small_sorted_lists();
    puts("3125 stable duplicate partition cases");
    return 0;
}

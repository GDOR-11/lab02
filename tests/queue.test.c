#include "../ces11_cqueue.h"
#include "../utils.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

// c11Stack mock {{{
/*

#include "../ces11_dlstack.h"

c11Stack *c11Stack_init([[maybe_unused]] size_t element_size) { return NULL; }
bool c11Stack_push([[maybe_unused]] c11Stack *stack,
                   [[maybe_unused]] void *elmt) {
    return false;
}
void c11Stack_free([[maybe_unused]] c11Stack *stack) {}
bool c11Stack_isEmpty([[maybe_unused]] c11Stack *stack) { return true; }
void *c11Stack_popReturn([[maybe_unused]] c11Stack *stack) { return NULL; }

*/
// }}}

bool processed[1000] = {};

void *process(void *ptr, void *acc) {
    int i = *(int *)acc;
    processed[i] = true;
    assert(*(int *)ptr == i * 2);
    *(int *)ptr *= 2;
    (*(int *)acc)++;
    return acc;
}

void *evilProcess(void *ptr, void *acc) {
    int i = *(int *)acc;
    if (i == 500)
        return NULL;
    processed[i] = false;
    assert(*(int *)ptr == i * 4);
    *(int *)ptr *= 2;
    (*(int *)acc)++;
    return acc;
}

bool compare(void *a, void *b) { return *(int *)b < *(int *)a; }

int main(void) {
    c11Queue *queue = c11Queue_init(sizeof(int));
    assert(c11Queue_isEmpty(queue));

    // ======== test rotating the queue ========
    for (int i = 0; i < 10000; i++) {
        c11Queue_push(queue, createReference(1, int));
        c11Queue_push(queue, createReference(1, int));
        c11Queue_pop(queue);
    }
    while (!c11Queue_isEmpty(queue))
        c11Queue_pop(queue);

    for (int i = 0; i < 1000; i++) {
        int val = i * 2;
        int *elmt = c11Queue_push(queue, &val);

        assert(elmt != NULL);
        assert(elmt != &val);
        assert(*elmt == val);

        assert(!c11Queue_isEmpty(queue));
        assert(*(int *)c11Queue_front(queue) == 0);
        assert(*(int *)c11Queue_back(queue) == val);
        assert((int *)c11Queue_back(queue) == elmt);

        int *copy = (int *)c11Queue_frontCopy(queue);
        assert(*copy == 0);
        free(copy);

        copy = (int *)c11Queue_backCopy(queue);
        assert(*copy == val);
        free(copy);
    }

    int initialValue = 0;
    int *finalValue = (int *)c11Queue_reduce(queue, process, &initialValue);
    assert(finalValue == &initialValue);
    assert(*finalValue == 1000);
    for (int i = 0; i < 1000; i++) {
        assert(processed[i]);
    }

    initialValue = 0;
    finalValue = (int*)c11Queue_reduce(queue, evilProcess, &initialValue);
    assert(finalValue == NULL);
    assert(initialValue == 500);
    for (int i = 0; i < 1000; i++) {
        assert(processed[i] == (i >= 500));
    }

    for (int i = 0; i < 499; i++) {
        c11Queue_pop(queue);
        assert(!c11Queue_isEmpty(queue));
        assert(*(int *)c11Queue_front(queue) == (i + 1) * 8);
        assert(*(int *)c11Queue_back(queue) == 999 * 4);
    }
    c11Queue_pop(queue);

    c11Queue_sort(queue, compare);

    for (int i = 999; i >= 500; i--) {
        int prev_front = *(int *)c11Queue_front(queue);
        int *elmt = c11Queue_popReturn(queue);
        assert(*elmt == prev_front);
        if (i != 500) {
            assert(*(int *)c11Queue_front(queue) == (i - 1) * 4);
            assert(*(int *)c11Queue_back(queue) == 500 * 4);
            assert(!c11Queue_isEmpty(queue));
        } else {
            assert(c11Queue_isEmpty(queue));
        }
        free(elmt);
    }

#define LEN 10
    int arr[LEN] = {8, 4, 6, 1, 5, 3, 6, 3, 7, 9};
    int sorted[LEN] = {9, 8, 7, 6, 6, 5, 4, 3, 3, 1};
    for (int i = 0; i < LEN; i++) {
        c11Queue_push(queue, &arr[i]);
    }
    c11Queue_sort(queue, compare);
    for (int i = 0; i < LEN; i++) {
        int *elmt = (int *)c11Queue_popReturn(queue);
        assert(*elmt == sorted[i]);
        free(elmt);
    }

    for (int i = 0; i < 500; i++) {
        c11Queue_push(queue, &i);
    }
    c11Queue_free(queue);

    return 0;
}

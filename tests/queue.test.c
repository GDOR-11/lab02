#include "../ces11_cqueue.h"
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

bool processed[1000] = {};

void process(void *ptr, size_t i) {
    processed[i] = true;
    assert(*(int *)ptr == (int)i * 2);
    *(int *)ptr *= 2;
}

int main(void) {
    c11Queue *queue = c11Queue_init(sizeof(int));
    assert(c11Queue_isEmpty(queue));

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

    c11Queue_forEach(queue, process);
    for (int i = 0; i < 1000; i++) {
        assert(processed[i]);
    }

    for (int i = 0; i < 500; i++) {
        c11Queue_pop(queue);
        assert(!c11Queue_isEmpty(queue));
        assert(*(int *)c11Queue_front(queue) == (i + 1) * 4);
        assert(*(int *)c11Queue_back(queue) == 999 * 4);
    }
    for (int i = 500; i < 1000; i++) {
        int prev_front = *(int *)c11Queue_front(queue);
        int *elmt = c11Queue_popReturn(queue);
        assert(*elmt == prev_front);
        if (i != 999) {
            assert(*(int *)c11Queue_front(queue) == (i + 1) * 4);
            assert(*(int *)c11Queue_back(queue) == 999 * 4);
            assert(!c11Queue_isEmpty(queue));
        } else {
            assert(c11Queue_isEmpty(queue));
        }
        free(elmt);
    }

    for (int i = 0; i < 500; i++) {
        c11Queue_push(queue, &i);
    }
    c11Queue_free(queue);

    return 0;
}

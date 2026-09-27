#include "../ces11_cqueue.h"
#include <assert.h>
#include <stdlib.h>

int main(void) {
    c11Queue *queue = c11Queue_init(sizeof(int));
    assert(c11Queue_isEmpty(queue));

    for (int i = 0; i < 1000; i++) {
        int *elmt = c11Queue_push(queue, &i);

        assert(elmt != NULL);
        assert(elmt != &i);
        assert(*elmt == i);

        assert(!c11Queue_isEmpty(queue));
        assert(*(int *)c11Queue_front(queue) == 0);
        assert(*(int *)c11Queue_back(queue) == i);
        assert((int *)c11Queue_back(queue) == elmt);

        int *copy = (int *)c11Queue_frontCopy(queue);
        assert(*copy == 0);
        free(copy);

        copy = (int *)c11Queue_backCopy(queue);
        assert(*copy == i);
        free(copy);
    }

    for (int i = 0; i < 500; i++) {
        c11Queue_pop(queue);
        assert(!c11Queue_isEmpty(queue));
        assert(*(int *)c11Queue_front(queue) == i + 1);
        assert(*(int *)c11Queue_back(queue) == 999);
    }
    for (int i = 500; i < 1000; i++) {
        int prev_front = *(int *)c11Queue_front(queue);
        int *elmt = c11Queue_popReturn(queue);
        assert(*elmt == prev_front);
        if (i != 999) {
            assert(*(int *)c11Queue_front(queue) == i + 1);
            assert(*(int *)c11Queue_back(queue) == 999);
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

#include "../ces11_dlstack.h"
#include <assert.h>
#include <stdlib.h>

int main(void) {
    c11Stack *stack = c11Stack_init(sizeof(int));
    assert(c11Stack_isEmpty(stack));

    for (int i = 0; i < 500; i++) {
        assert(c11Stack_push(stack, &i));

        assert(!c11Stack_isEmpty(stack));
        assert(*(int *)c11Stack_top(stack) == i);

        int *copy = (int *)c11Stack_topCopy(stack);
        assert(*copy == i);
        free(copy);
    }
    for (int i = 500; i < 1000; i++) {
        int *p = malloc(sizeof(int));
        *p = i;
        assert(c11Stack_movePush(stack, p));

        assert(!c11Stack_isEmpty(stack));
        assert(*(int *)c11Stack_top(stack) == i);
    }

    for (int i = 999; i >= 500; i--) {
        c11Stack_pop(stack);
        assert(!c11Stack_isEmpty(stack));
        assert(*(int *)c11Stack_top(stack) == i - 1);
    }
    for (int i = 499; i >= 0; i--) {
        int prev_top = *(int *)c11Stack_top(stack);
        int *elmt = c11Stack_popReturn(stack);
        assert(*elmt == prev_top);
        if (i != 0) {
            assert(*(int *)c11Stack_top(stack) == i - 1);
            assert(!c11Stack_isEmpty(stack));
        } else {
            assert(c11Stack_isEmpty(stack));
        }
        free(elmt);
    }

    for (int i = 0; i < 500; i++) {
        c11Stack_push(stack, &i);
    }
    c11Stack_free(stack);

    return 0;
}


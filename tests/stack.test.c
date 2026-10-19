#include "../ces11_dlstack.h"
#include <assert.h>
#include <stdlib.h>

bool processed[1000] = {};

void *process(void *ptr, void *acc) {
    int i = *(int *)acc;
    processed[i] = true;
    assert(*(int *)ptr == i * 2);
    *(int *)ptr *= 2;
    (*(int *)acc)--;
    return acc;
}

void *evilProcess(void *ptr, void *acc) {
    int i = *(int *)acc;
    if (i == 500)
        return NULL;
    processed[i] = false;
    assert(*(int *)ptr == i * 4);
    *(int *)ptr *= 2;
    (*(int *)acc)--;
    return acc;
}

bool compare(void *a, void *b) { return *(int *)a < *(int *)b; }

int main(void) {
    c11Stack *stack = c11Stack_init(sizeof(int));
    assert(c11Stack_isEmpty(stack));

    for (int i = 0; i < 500; i++) {
        int val = i * 2;
        assert(c11Stack_push(stack, &val));

        assert(!c11Stack_isEmpty(stack));
        assert(*(int *)c11Stack_top(stack) == val);

        int *copy = (int *)c11Stack_topCopy(stack);
        assert(*copy == val);
        free(copy);
    }
    for (int i = 500; i < 1000; i++) {
        int *p = malloc(sizeof(int));
        *p = i * 2;
        assert(c11Stack_movePush(stack, p));

        assert(!c11Stack_isEmpty(stack));
        assert(*(int *)c11Stack_top(stack) == i * 2);
    }

    int initialValue = 999;
    int *finalValue = (int *)c11Stack_reduce(stack, process, &initialValue);
    assert(finalValue == &initialValue);
    assert(*finalValue == -1);
    for (int i = 0; i < 1000; i++) {
        assert(processed[i]);
    }

    initialValue = 999;
    C11SFailsafeReduceResult result =
        c11Stack_failsafeReduce(stack, evilProcess, &initialValue);
    assert(!result.success);
    assert(result.finalValue == &initialValue);
    assert(*(int *)result.finalValue == 500);

    for (int i = 999; i >= 502; i--) {
        c11Stack_pop(stack);
        assert(!c11Stack_isEmpty(stack));
        assert(*(int *)c11Stack_top(stack) == (i - 1) * 8);
    }
    c11Stack_pop(stack);
    c11Stack_pop(stack);

    c11Stack_sort(stack, compare);

    for (int i = 0; i < 500; i++) {
        int prev_top = *(int *)c11Stack_top(stack);
        int *elmt = c11Stack_popReturn(stack);
        assert(*elmt == prev_top);
        if (i != 499) {
            assert(*(int *)c11Stack_top(stack) == (i + 1) * 4);
            assert(!c11Stack_isEmpty(stack));
        } else {
            assert(c11Stack_isEmpty(stack));
        }
        free(elmt);
    }

#define LEN 10
    int arr[LEN] = {8, 4, 6, 1, 5, 3, 6, 3, 7, 9};
    int sorted[LEN] = {1, 3, 3, 4, 5, 6, 6, 7, 8, 9};
    for (int i = 0; i < LEN; i++) {
        c11Stack_push(stack, &arr[i]);
    }
    c11Stack_sort(stack, compare);
    for (int i = 0; i < LEN; i++) {
        int *elmt = (int *)c11Stack_popReturn(stack);
        assert(*elmt == sorted[i]);
        free(elmt);
    }

    for (int i = 0; i < 500; i++) {
        c11Stack_push(stack, &i);
    }
    c11Stack_free(stack);

    return 0;
}

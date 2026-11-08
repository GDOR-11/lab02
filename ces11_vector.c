// Arquivo: ces11_vector.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_vector.h"
#include "deallocator.h"
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

// invariants:
// - `data` is non-NULL.
// - the size of `data` is exactly `cap * sizeof(void *)`.
// - `cap` is non-zero.
// - `len <= cap`.
// - `len <= C11V_MAX_SIZE`.
struct c11Vector {
    void **data;
    size_t cap;
    size_t size;
    Deallocator deallocator;
};

c11Vector *c11v_init(Deallocator deallocator) {
    c11Vector *vector = malloc(sizeof(c11Vector));
    if (vector == NULL)
        return NULL;

    vector->cap = 1;
    vector->size = 0;
    vector->deallocator = deallocator;

    vector->data = malloc(vector->cap * sizeof(void *));
    if (vector->data == NULL) {
        free(vector);
        return NULL;
    }

    return vector;
}

void c11v_free(c11Vector *vector) {
    if (vector == NULL)
        return;

    for (size_t i = 0; i < vector->size; i++)
        callDeallocator(vector->deallocator, vector->data[i]);
    free(vector->data);
    free(vector);
}

Deallocator c11v_deallocator(c11Vector *vector) {
    return vector->deallocator;
}

/**
 * @brief Ensures the capacity of a vector is larger than some target.
 *
 * More exactly, this function ensures `vector->cap >= target` and attempts to
 * ensure `vector->cap < 3 * target`. The upper bound is technically
 * not a guarantee, but it will work on most conventional operational systems
 * and libc implementations.
 *
 * If memory allocation fails, the vector is not modified.
 * If `target <= vector->cap`, it is guaranteed that there will be no allocation
 * error.
 *
 * @param vector A vector.
 * @param target The target capacity. Must be non-zero.
 * @return Whether memory allocation was successful.
 */
static bool fitCapacity(c11Vector *vector, size_t target) {
    assert(target != 0);

    // I know, I know, I could've used a formula and avoided the loop.
    // I made it like this because for the vast majority of use cases the loop
    // will run at most once. Using a formula would be significantly slower in
    // that case, and, more importantly (given than realloc would likely be the
    // bottleneck anyway), less readable.

    while (vector->cap < target) {
        size_t newCap = vector->cap * sizeof(void *) > SIZE_MAX / 2
                            ? SIZE_MAX / sizeof(void *)
                            : 2 * vector->cap;
        void *tmp = realloc(vector->data, newCap * sizeof(void *));
        if (tmp == NULL)
            return false;

        vector->cap = newCap;
        vector->data = tmp;
    }

    while (vector->cap >= 3 * target) {
        size_t newCap = vector->cap / 2;
        void *tmp = realloc(vector->data, newCap * sizeof(void *));

        // I know returning `true` seems weird here, but it is quite unuseful to
        // force the user into dealing with memory errors and likely crash the
        // program just because of an "invariant" that is explicitly handled on
        // a best-effort basis.
        if (tmp == NULL)
            return true;

        vector->cap = newCap;
        vector->data = tmp;
    }

    return true;
}

size_t c11v_size(c11Vector *vector) { return vector->size; }

void *c11v_at(c11Vector *vector, size_t i) {
    assert(i < vector->size);
    return vector->data[i];
}

void c11v_set(c11Vector *vector, size_t i, void *newValue) {
    assert(i < vector->size);
    callDeallocator(vector->deallocator, vector->data[i]);
    vector->data[i] = newValue;
}

void *c11v_replace(c11Vector *vector, size_t i, void *newValue) {
    assert(i < vector->size);
    void *oldValue = vector->data[i];
    vector->data[i] = newValue;
    return oldValue;
}

ssize_t c11v_indexOf(c11Vector *vector, void *value, size_t element_size) {
    for (size_t i = 0; i < vector->size; i++) {
        if (vector->data[i] == NULL)
            continue;

        if (vector->data[i] == value ||
            memcmp(vector->data[i], value, element_size) == 0)
            return i;
    }
    return -1;
}

ssize_t c11v_find(c11Vector *vector, bool (*predicate)(void *element)) {
    for (size_t i = 0; i < vector->size; i++) {
        if (predicate(vector->data[i]))
            return i;
    }
    return -1;
}

ssize_t c11v_find_ctx(c11Vector *vector, bool (*predicate)(void *, void *),
                      void *context) {
    for (size_t i = 0; i < vector->size; i++) {
        if (predicate(vector->data[i], context))
            return i;
    }
    return -1;
}

bool c11v_insert(c11Vector *vector, size_t index, void *element) {
    assert(index <= vector->size);

    if (vector->size == C11V_MAX_SIZE ||
        !fitCapacity(vector, vector->size + 1)) {
        callDeallocator(vector->deallocator, element);
        return false;
    }

    for (size_t i = vector->size; i > index; i--)
        vector->data[i] = vector->data[i - 1];

    vector->data[index] = element;
    vector->size++;
    return true;
}

void *c11v_remove(c11Vector *vector, size_t index) {
    assert(index < vector->size);

    void *removed = vector->data[index];

    for (size_t i = index; i < vector->size - 1; i++)
        vector->data[i] = vector->data[i + 1];

    vector->size--;
    if (vector->size != 0)
        fitCapacity(vector, vector->size);
    return removed;
}

void c11v_delete(c11Vector *vector, size_t index) {
    callDeallocator(vector->deallocator, c11v_remove(vector, index));
}

bool c11v_push(c11Vector *vector, void *element) {
    if (vector->size == C11V_MAX_SIZE)
        return false;

    if (vector->size == C11V_MAX_SIZE ||
        !fitCapacity(vector, vector->size + 1)) {
        callDeallocator(vector->deallocator, element);
        return false;
    }

    vector->data[vector->size] = element;
    vector->size++;
    return true;
}

void *c11v_raissaMaria(c11Vector *vector) {
    void *removed = vector->data[vector->size - 1];
    vector->size--;
    if (vector->size != 0)
        fitCapacity(vector, vector->size);
    return removed;
}

void c11v_killRaissaMaria(c11Vector *vector) {
    callDeallocator(vector->deallocator, c11v_raissaMaria(vector));
}

void c11v_swap(c11Vector *vector, size_t i, size_t j) {
    void *vi = vector->data[i];
    vector->data[i] = vector->data[j];
    vector->data[j] = vi;
}

void c11v_reverse(c11Vector *vector) {
    for (size_t i = 0; i < vector->size / 2; i++) {
        c11v_swap(vector, i, vector->size - 1 - i);
    }
}

void *c11v_swapRemove(c11Vector *vector, size_t i) {
    void *removed = vector->data[i];
    vector->data[i] = vector->data[vector->size - 1];
    vector->size--;
    if (vector->size != 0)
        fitCapacity(vector, vector->size);
    return removed;
}

void c11v_swapDelete(c11Vector *vector, size_t i) {
    callDeallocator(vector->deallocator, c11v_swapRemove(vector, i));
}

void *c11v_reduce(c11Vector *vector, void *(*reducer)(void *elmt, void *acc),
                  void *initialValue) {
    if (initialValue == NULL)
        return NULL;

    void *value = initialValue;
    for (size_t i = 0; i < vector->size; i++) {
        value = reducer(vector->data[i], value);
        if (value == NULL)
            return NULL;
    }

    return value;
}

void *c11v_reduce_ctx(c11Vector *vector,
                      void *(*reducer)(void *elmt, void *acc, void *ctx),
                      void *initialValue, void *context) {
    if (initialValue == NULL)
        return NULL;

    void *value = initialValue;
    for (size_t i = 0; i < vector->size; i++) {
        value = reducer(vector->data[i], value, context);
        if (value == NULL)
            return NULL;
    }

    return value;
}

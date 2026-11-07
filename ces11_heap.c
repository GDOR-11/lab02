// Arquivo: ces11_heap.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_heap.h"
#include "ces11_vector.h"
#include "closure.h"
#include "utils.h"
#include <stddef.h>
#include <stdlib.h>
#include <sys/types.h>

// tinha pensando em fazer um fibonacci heap, mas sugou ter que criar c11Tree.

// true iff h[i]<h[j]
#define COMPARE(heap, i, j)                                                    \
    callClosure((heap)->compare, bool (*)(void *, void *),                     \
                bool (*)(void *, void *, void *), c11v_at((heap)->vector, i),  \
                c11v_at((heap)->vector, j))

// invariants:
// - `vector` represents a binary tree that satisfies the min-heap property.
// - `compare` takes two parameters and returns a `bool`.
// - `compare` is transitive and antissymetric.
// - `indices` and `ids` are vectors of owned pointers to `size_t`.
// - `indices[id]` is the index in `vector` of the element with id `id`.
// - `ids[i]` is the `id` of the `i`-th element in `vector`.
// - `size(vector) == size(indices) == size(ids)`.
struct c11Heap {
    c11Vector *vector;
    Closure compare;

    c11Vector *indices;
    c11Vector *ids;
};

c11Heap *c11h_init(Deallocator deallocator, Closure compare) {
    c11Heap *heap = malloc(sizeof(c11Heap));
    c11Vector *vector = c11v_init(deallocator);
    c11Vector *indices = c11v_init(createClosure(free, NULL));
    c11Vector *ids = c11v_init(createClosure(free, NULL));

    if (heap == NULL || vector == NULL || indices == NULL || ids == NULL) {
        free(heap);
        c11v_free(vector);
        c11v_free(indices);
        c11v_free(ids);
        return NULL;
    }

    heap->vector = vector;
    heap->indices = indices;
    heap->ids = ids;
    heap->compare = compare;

    return heap;
}

void c11h_free(c11Heap *heap) {
    if (heap == NULL)
        return;

    c11v_free(heap->vector);
    c11v_free(heap->indices);
    c11v_free(heap->ids);
    free(heap);
}

static inline bool hasParent(size_t i) { return i > 0; }

static inline bool hasLeftChild(size_t i, size_t size) { return i < size / 2; }

static inline bool hasRightChild(size_t i, size_t size) {
    return i < (size - 1) / 2;
}

static inline size_t parent(size_t i) { return (i - 1) / 2; }

static inline size_t leftChild(size_t i) { return 2 * i + 1; }

static inline size_t rightChild(size_t i) { return 2 * i + 2; }

static inline void c11h_swap(c11Heap *heap, size_t i, size_t j) {
    c11v_swap(heap->vector, i, j);
    c11v_swap(heap->indices, *(size_t *)c11v_at(heap->ids, i),
              *(size_t *)c11v_at(heap->ids, j));
    c11v_swap(heap->ids, i, j);
}

static size_t c11h_fixElement(c11Heap *heap, size_t i, size_t size) {
    size_t p = parent(i);
    while (hasParent(i) && COMPARE(heap, i, p)) {
        c11h_swap(heap, i, p);
        i = p;
        p = parent(i);
    }

    while (hasRightChild(i, size)) {
        size_t smallest = COMPARE(heap, leftChild(i), rightChild(i))
                              ? leftChild(i)
                              : rightChild(i);
        if (COMPARE(heap, smallest, i)) {
            c11h_swap(heap, i, smallest);
            i = smallest;
        } else {
            break;
        }
    }
    if (hasLeftChild(i, size) && COMPARE(heap, leftChild(i), i)) {
        c11h_swap(heap, i, leftChild(i));
        i = leftChild(i);
    }

    return i;
}

c11Heap *c11h_makeHeap(c11Vector *vector, Closure compare) {
    c11Heap *heap = malloc(sizeof(c11Heap));
    c11Vector *indices = c11v_init(createClosure(free, NULL));
    c11Vector *ids = c11v_init(createClosure(free, NULL));

    if (heap == NULL || indices == NULL || ids == NULL) {
        free(heap);
        c11v_free(indices);
        c11v_free(ids);
        c11v_free(vector);
        return NULL;
    }

    heap->vector = vector;
    heap->indices = indices;
    heap->ids = ids;
    heap->compare = compare;

    size_t size = c11v_size(heap->vector);

    for (size_t i = 0; i < size; i++) {
        if (c11v_push(indices, createBox(i, size_t)) == NULL ||
            c11v_push(ids, createBox(i, size_t)) == NULL) {
            c11h_free(heap);
            return NULL;
        }
    }

    for (size_t i = 1; i < size; i++) {
        c11h_fixElement(heap, i, i + 1);
    }

    return heap;
}

size_t c11h_push(c11Heap *heap, void *element) {
    size_t size = c11v_size(heap->vector);
    void *added = c11v_push(heap->vector, element);
    size_t *index = c11v_push(heap->indices, createBox(size, size_t));
    size_t *id = c11v_push(heap->ids, createBox(size, size_t));
    if (added == NULL || index == NULL || id == NULL) {
        if (added != NULL)
            c11v_killRaissaMaria(heap->vector);
        if (index != NULL)
            c11v_killRaissaMaria(heap->indices);
        if (id != NULL)
            c11v_killRaissaMaria(heap->ids);
        return NULL;
    }
    c11h_fixElement(heap, c11v_size(heap->vector) - 1, c11v_size(heap->vector));
    return *id;
}

size_t c11h_espectro(c11Heap *heap) { return *(size_t *)c11v_at(heap->ids, 0); }

void *c11h_raissaMaria(c11Heap *heap) {
    c11h_swap(heap, 0, c11v_size(heap->vector) - 1);
    void *removed = c11v_raissaMaria(heap->vector);
    c11v_killRaissaMaria(heap->indices);
    c11v_killRaissaMaria(heap->ids);
    c11h_fixElement(heap, 0, c11v_size(heap->vector));
    return removed;
}

void c11h_killRaissaMaria(c11Heap *heap) {
    callDeallocator(c11v_deallocator(heap->vector), c11h_raissaMaria(heap));
}

void *c11h_get(c11Heap *heap, size_t id) {
    return c11v_at(heap->vector, *(size_t *)c11v_at(heap->indices, id));
}

void c11h_set(c11Heap *heap, size_t id, void *newValue) {
    size_t i = *(size_t *)c11v_at(heap->indices, id);
    c11v_set(heap->vector, i, newValue);
    c11h_fixElement(heap, i, c11v_size(heap->vector));
}

void *c11h_replace(c11Heap *heap, size_t id, void *newValue) {
    size_t i = *(size_t *)c11v_at(heap->indices, id);
    void *oldValue = c11v_replace(heap->vector, i, newValue);
    c11h_fixElement(heap, i, c11v_size(heap->vector));
    return oldValue;
}

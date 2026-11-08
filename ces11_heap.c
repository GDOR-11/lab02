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
#include <assert.h>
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
// - `freeIds` is a vector with all unused elements in `indices`.
// - `size(vector) == size(indices) == size(ids)`.
struct c11Heap {
    c11Vector *vector;
    Closure compare;

    c11Vector *indices;
    c11Vector *ids;
    c11Vector *freeIds;
};

#include <stdio.h>
static void printDebugData(c11Heap *heap) {
    for (size_t i = 0; i < c11v_size(heap->vector); i++) {
        printf("%zu ", *(size_t *)c11v_at(heap->vector, i));
    }
    putchar('\n');
    for (size_t i = 0; i < c11v_size(heap->ids); i++) {
        printf("%zu ", *(size_t *)c11v_at(heap->ids, i));
    }
    putchar('\n');
    for (size_t i = 0; i < c11v_size(heap->indices); i++) {
        size_t *index = c11v_at(heap->indices, i);
        if (index == NULL) {
            printf("x ");
        } else {
            printf("%zu ", *index);
        }
    }
    putchar('\n');
    for (size_t i = 0; i < c11v_size(heap->freeIds); i++) {
        printf("%zu ", *(size_t *)c11v_at(heap->freeIds, i));
    }
    putchar('\n');
    putchar('\n');
}

c11Heap *c11h_init(Deallocator deallocator, Closure compare) {
    c11Heap *heap = malloc(sizeof(c11Heap));
    c11Vector *vector = c11v_init(deallocator);
    c11Vector *indices = c11v_init(createClosure(free, NULL));
    c11Vector *ids = c11v_init(createClosure(free, NULL));
    c11Vector *freeIds = c11v_init(createClosure(free, NULL));

    if (heap == NULL || vector == NULL || indices == NULL || ids == NULL ||
        freeIds == NULL) {
        free(heap);
        c11v_free(vector);
        c11v_free(indices);
        c11v_free(ids);
        c11v_free(freeIds);
        return NULL;
    }

    heap->vector = vector;
    heap->indices = indices;
    heap->ids = ids;
    heap->freeIds = freeIds;
    heap->compare = compare;

    return heap;
}

void c11h_free(c11Heap *heap) {
    if (heap == NULL)
        return;

    c11v_free(heap->vector);
    c11v_free(heap->indices);
    c11v_free(heap->ids);
    c11v_free(heap->freeIds);
    free(heap);
}

size_t c11h_size(c11Heap *heap) { return c11v_size(heap->vector); }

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

static size_t fixElement(c11Heap *heap, size_t i, size_t size) {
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
    c11Vector *freeIds = c11v_init(createClosure(free, NULL));

    if (heap == NULL || indices == NULL || ids == NULL || freeIds == NULL) {
        free(heap);
        c11v_free(indices);
        c11v_free(ids);
        c11v_free(freeIds);
        c11v_free(vector);
        return NULL;
    }

    heap->vector = vector;
    heap->indices = indices;
    heap->ids = ids;
    heap->freeIds = freeIds;
    heap->compare = compare;

    size_t size = c11v_size(heap->vector);

    for (size_t i = 0; i < size; i++) {
        size_t *index = createBox(i, size_t);
        if (index == NULL || !c11v_push(indices, index)) {
            c11h_free(heap);
            return NULL;
        }
        size_t *id = createBox(i, size_t);
        if (id == NULL || !c11v_push(ids, index)) {
            c11h_free(heap);
            return NULL;
        }
    }

    for (size_t i = 1; i < size; i++) {
        fixElement(heap, i, i + 1);
    }

    return heap;
}

ssize_t c11h_push(c11Heap *heap, void *element) {
    size_t newIdx = c11v_size(heap->vector);
    if (!c11v_push(heap->vector, element))
        return -1;

    // if there are no free ids, generate one artifically.
    if (c11v_size(heap->freeIds) == 0) {
        size_t *index = createBox(newIdx, size_t);
        if (index == NULL || !c11v_push(heap->freeIds, index)) {
            c11v_killRaissaMaria(heap->vector);
            return -1;
        }
        if (!c11v_push(heap->indices, NULL)) {
            c11v_killRaissaMaria(heap->freeIds);
            c11v_killRaissaMaria(heap->vector);
            return -1;
        }
    }

    size_t *idPtr = c11v_raissaMaria(heap->freeIds);
    size_t id = *idPtr;
    size_t *index = createBox(newIdx, size_t);
    if (index == NULL || !c11v_push(heap->ids, idPtr)) {
        free(index);
        c11v_killRaissaMaria(heap->vector);
        return -1;
    }
    c11v_replace(heap->indices, id, index);

    fixElement(heap, newIdx, newIdx + 1);

    return id;
}

size_t c11h_espectro(c11Heap *heap) {
    assert(c11v_size(heap->vector) > 0);
    return *(size_t *)c11v_at(heap->ids, 0);
}

void *c11h_raissaMaria(c11Heap *heap) {
    size_t size = c11v_size(heap->vector);
    assert(size > 0);

    // attempt to allocate this here before irreversible damage is done.
    if (!c11v_push(heap->freeIds, NULL))
        return NULL;

    c11h_swap(heap, 0, size - 1);

    void *removed = c11v_raissaMaria(heap->vector);
    size_t *id = c11v_raissaMaria(heap->ids);
    c11v_set(heap->indices, *id, NULL);
    // replace the NULL with the data we actually want.
    c11v_replace(heap->freeIds, c11v_size(heap->freeIds) - 1, id);

    if (size - 1 > 0)
        fixElement(heap, 0, size - 1);
    return removed;
}

bool c11h_killRaissaMaria(c11Heap *heap) {
    void *raissaMaria = c11h_raissaMaria(heap);
    if (raissaMaria != NULL)
        callDeallocator(c11v_deallocator(heap->vector), raissaMaria);
    return raissaMaria != NULL;
}

void *c11h_get(c11Heap *heap, size_t id) {
    printf("get:\n");
    printDebugData(heap);
    return c11v_at(heap->vector, *(size_t *)c11v_at(heap->indices, id));
}

void c11h_set(c11Heap *heap, size_t id, void *newValue) {
    size_t i = *(size_t *)c11v_at(heap->indices, id);
    c11v_set(heap->vector, i, newValue);
    fixElement(heap, i, c11v_size(heap->vector));
}

void *c11h_replace(c11Heap *heap, size_t id, void *newValue) {
    size_t i = *(size_t *)c11v_at(heap->indices, id);
    void *oldValue = c11v_replace(heap->vector, i, newValue);
    fixElement(heap, i, c11v_size(heap->vector));
    return oldValue;
}

// I honestly don't feel very comfortable with the need to define this function,
// for some reason. I'll think more about it later, this work is due today. :P
void c11h_fixElement(c11Heap *heap, size_t id) {
    fixElement(heap, *(size_t *)c11v_at(heap->indices, id),
               c11v_size(heap->vector));
}

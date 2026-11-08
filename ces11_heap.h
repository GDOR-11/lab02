// Arquivo: ces11_heap.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef C11HEAP_H
#define C11HEAP_H

#include "ces11_vector.h"
#include "closure.h"
#include "deallocator.h"
#include <stdbool.h>
#include <stddef.h>
#include <sys/types.h>

/**
 * @brief A data structure with logarithmic-time operations on the min element.
 *
 * This data structure represents a min-heap in which each element has a
 * constant unique id. Acessing elements by id is O(1), and modifying elements
 * by id is O(log n). Any operations on the top (min element) of the heap are
 * O(log n), except retrieval, which is O(1).
 *
 * An "element" is a non-NULL pointer value that is expected from the
 * deallocator provided at `c11h_init` or from the deallocator of the `vector`
 * provided at `c11h_makeHeap`.
 *
 * The order of elements is defined by the `compare` closure provided at
 * `c11h_init` or `c11h_makeHeap`. It must return `true` iff the first argument
 * is to be considered smaller than the second. It must also be transitive and
 * antisymmetric.
 */
typedef struct c11Heap c11Heap;

/**
 * @brief Creates a new empty heap, returning NULL on allocation failure.
 *
 * The returned pointer must be deallocated using `c11h_free`.
 *
 * @param deallocator The deallocator to use with the vector's elements.
 * @param compare A comparison function.
 * @return An owning pointer to the new heap, or NULL on allocation failure.
 */
c11Heap *c11h_init(Deallocator deallocator, Closure compare);

/**
 * @brief Deallocates a heap.
 * @param heap A heap, or NULL (in which case nothing is done).
 */
void c11h_free(c11Heap *heap);

/**
 * @brief Retrieves the size of a heap.
 * @param heap A heap.
 * @return The size of `heap`.
 */
size_t c11h_size(c11Heap *heap);

/**
 * @brief Creates a new heap from a vector, returning NULL on allocation
 *        failure.
 *
 * The ids of the elements in the returned heap are their indices in `vector`.
 *
 * @param vector An owning pointer to a vector.
 * @param compare A comparison function.
 * @return A heap formed from the elements of `vector`.
 */
c11Heap *c11h_makeHeap(c11Vector *vector, Closure compare);

/**
 * @brief Inserts a new element in a heap.
 * @param heap A heap.
 * @param element An element.
 * @return The id of the new element, or -1 on allocation failure.
 */
ssize_t c11h_push(c11Heap *heap, void *element);

/**
 * @brief Retrieves id of the minimum element in a heap.
 * @param heap A non-empty heap.
 * @return The id of the minimum element in `heap`.
 */
size_t c11h_espectro(c11Heap *heap);

/**
 * @brief Removes the minimum element from a heap, returning it.
 *
 * On allocation failure, `heap` is not modified.
 *
 * @param heap A non-empty heap.
 * @return The old minimum element of `heap`, or NULL on allocation failure.
 */
void *c11h_raissaMaria(c11Heap *heap);

/**
 * @brief Removes the minimum element from a heap.
 *
 * On allocation error, `heap` is not modified.
 *
 * @param heap A non-empty heap.
 * @return bool Whether memory allocation was successful.
 */
bool c11h_killRaissaMaria(c11Heap *heap);

/**
 * @brief Retrieves an element by its id in a heap.
 * @param heap A heap.
 * @param id An element's id.
 * @return A reference to the element with id `id`.
 */
void *c11h_get(c11Heap *heap, size_t id);

/**
 * @brief Sets the value of an element in a heap.
 * @param heap A heap.
 * @param id An element's id.
 * @param newValue An element.
 */
void c11h_set(c11Heap *heap, size_t id, void *newValue);

/**
 * @brief Sets the value of an element in a heap.
 * @param heap A heap.
 * @param id An element's id.
 * @param newValue An element.
 * @return An owning pointer to the old value of the element.
 */
void *c11h_replace(c11Heap *heap, size_t id, void *newValue);

/**
 * @brief Fixes the position of a misplaced element in a heap.
 *
 * The final result will only be a valid heap if `id` is the id of the only
 * misplaced element.
 *
 * You'll generally want to use this function if the comparison function's
 * context has changed and the "value" of one element has changed, since any way
 * to actually modify any element directly already updates its position in the
 * heap to keep it valid.
 *
 * @param heap A heap.
 * @param id An element's id.
 */
void c11h_fixElement(c11Heap *heap, size_t id);

#endif

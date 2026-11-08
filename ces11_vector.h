// Arquivo: ces11_vector.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11VECTOR_H
#define CES11VECTOR_H

#include "deallocator.h"
#include <limits.h>
#include <stddef.h>
#include <sys/types.h>

#define C11V_MAX_SIZE SSIZE_MAX

/**
 * @brief A general-purpose linear data structure. Random access is O(1), and
 *        insertion/removal at the end is amortized O(1).
 *
 * An "element" is a pointer value that is expected from the deallocator
 * provided at `c11v_init`. This implies NULL can be an element, as long as it
 * is properly handled by the deallocator.
 *
 * The maximum size of a vector is represented by the macro C11V_MAX_SIZE.
 * Attempting to create bigger vectors will be treated as allocation errors
 * throughout this library's functions, even if allocation were to succeed.
 */
typedef struct c11Vector c11Vector;

/**
 * @brief Creates a new empty vector, returning NULL on allocation failure.
 *
 * The returned pointer must be deallocated using `c11v_free`.
 *
 * @param deallocator The deallocator to use with the vector's elements.
 * @return An owning pointer to the new vector, or NULL on allocation failure.
 */
c11Vector *c11v_init(Deallocator deallocator);

/**
 * @brief Deallocates a vector.
 * @param vector A vector, or NULL (in which case nothing is done).
 */
void c11v_free(c11Vector *vector);

/**
 * @brief Returns the element deallocator of a vector.
 * @param vector A vector.
 * @return The element deallocator of `vector`.
 */
Deallocator c11v_deallocator(c11Vector *vector);

/**
 * @brief Retrieves the length of a vector.
 * @param vector A vector.
 * @return The length of `vector`.
 */
size_t c11v_size(c11Vector *vector);

/**
 * @brief Retrieves an element in a vector by index.
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 * @return A reference to the `i`-th element of `vector`.
 */
void *c11v_at(c11Vector *vector, size_t i);

/**
 * @brief Sets the value of an element in a vector.
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 * @param newValue An element.
 */
void c11v_set(c11Vector *vector, size_t i, void *newValue);

/**
 * @brief Sets the value of an element in a vector.
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 * @param newValue An element.
 * @return An owning pointer to the old value of the element.
 */
void *c11v_replace(c11Vector *vector, size_t i, void *newValue);

/**
 * @brief Retrieves the first index of a value in a vector.
 *
 * This function performs byte-by-byte comparison on the first `element_size`
 * bytes of each value. If you wish to have a custom comparison function, use
 * `c11v_find_ctx(v, cmp, val)` instead.
 *
 * It is your responsability to avoid undefined behaviour by passing appropriate
 * values to `element_size`.
 *
 * For convenience, NULL elements are skipped, so calling this function on a
 * vector with some NULL elements does not lead to NULL pointer dereferencing.
 *
 * @param vector A vector.
 * @param value A reference to a value.
 * @param element_size How many bytes to compare.
 * @return The first index where `value` appears, if it does. Otherwise, -1.
 */
ssize_t c11v_indexOf(c11Vector *vector, void *value, size_t element_size);

/**
 * @brief Retrieves the first index that satisfies a predicate in a vector.
 * @param vector A vector.
 * @param predicate A predicate, which takes a reference to an element.
 * @return The first index that satisfies `predicate`, if any. Otherwise -1.
 */
ssize_t c11v_find(c11Vector *vector, bool (*predicate)(void *element));

/**
 * @brief Retrieves the first index that satisfies a predicate in a vector.
 *
 * `predicate` takes as paremeters a reference to an element and the `context`
 * reference.
 *
 * @param vector A vector.
 * @param predicate A predicate.
 * @param context The context to be given to `predicate`.
 * @return The first index that satisfies `predicate`, if any. Otherwise -1.
 */
ssize_t c11v_find_ctx(c11Vector *vector,
                      bool (*predicate)(void *element, void *context),
                      void *context);

/**
 * @brief Inserts an element into a vector at a specified index, preserving the
 *        order of the other elements.
 *
 * On allocation failure, `vector` isn't modified.
 *
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i <= c11v_size(vector)`).
 * @param element An element.
 * @return Whether memory allocation was successful.
 */
bool c11v_insert(c11Vector *vector, size_t i, void *element);

/**
 * @brief Removes an element from a vector at a specified index, preserving the
 *        order of the other elements.
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 * @return An owning pointer to the removed element.
 */
void *c11v_remove(c11Vector *vector, size_t i);

/**
 * @brief Removes an element from a vector at a specific index, preserving the
 * order of the other elements.
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 */
void c11v_delete(c11Vector *vector, size_t index);

/**
 * @brief Inserts an element at the end of a vector, preserving the order of the
 *        other elements.
 *
 * On allocation failure, `vector` isn't modified.
 *
 * @param vector A vector.
 * @param element An element.
 * @return Whether memory allocation was successful.
 */
bool c11v_push(c11Vector *vector, void *element);

/**
 * @brief Removes an element from the end of a vector, preserving the order of
 *        the other elements.
 * @param vector A vector.
 * @return An owning pointer to the removed element.
 */
void *c11v_raissaMaria(c11Vector *vector);

/**
 * @brief Removes an element from the end of a vector, preserving the order of
 *        the other elements.
 * @param vector A vector.
 */
void c11v_killRaissaMaria(c11Vector *vector);

/**
 * @brief Swaps two elements in a vector.
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 * @param j A valid index (i.e. `0 <= j < c11v_size(vector)`).
 */
void c11v_swap(c11Vector *vector, size_t i, size_t j);

/**
 * @brief Reverses the order of all elements in a vector in-place.
 * @param vector A vector.
 */
void c11v_reverse(c11Vector *vector);

/**
 * @brief Removes an element from a vector.
 *
 * All elements are kept in place, except for the last one, which will be placed
 * at index `i`.
 *
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 * @return An owning pointer to the removed element.
 */
void *c11v_swapRemove(c11Vector *vector, size_t i);

/**
 * @brief Removes an element from a vector.
 *
 * All elements are kept in place, except for the last one, which will be placed
 * at index `i`.
 *
 * @param vector A vector.
 * @param i A valid index (i.e. `0 <= i < c11v_size(vector)`).
 */
void c11v_swapDelete(c11Vector *vector, size_t i);

/**
 * @brief Executes a function for each element of a vector in order, passing the
 *        return value of the previous call as parameter to the current.
 *
 * `reducer` takes as parameters a reference to the current element and a
 * pointer to the current value of the accumulator. The accumulator and the
 * returned pointer are owning pointers iff `initialValue` is an owning pointer.
 *
 * If you decide `reducer` can return a reference to `*elmt`, then, for the
 * lifetime of the returned reference:
 * - if `vector` is an owning vector, it is borrowed.
 * - if `vector` is a reference vector, the owner of its pointee is borrowed.
 *
 * This function can be used to modify the vector through the `elmt` reference
 * given to `reducer`.
 *
 * This function assumes the accumulator should always be non-NULL.
 * This function returns NULL iff `initialValue` is NULL or, at any point,
 * `reducer` returns NULL. These are considered user-code failure and handled
 * for convenience.
 *
 * @param vector A vector.
 * @param reducer A reducer function.
 * @param initialValue The initial value of the accumulator.
 * @return The final value of the accumulator, or NULL on user-code failure.
 */
void *c11v_reduce(c11Vector *vector, void *(*reducer)(void *elmt, void *acc),
                  void *initialValue);

/**
 * @brief Executes a function for each element of a vector in order, passing the
 *        return value of the previous call as parameter to the current.
 *
 * This function is identical to `c11v_reduce`, except for the fact that there
 * is an extra parameter, `context`: a reference that is passed to `reducer` and
 * should not be modified by it (not because of any technical reason, it's just
 * stupid to do so, although it is to be expected from emacs users).
 *
 * @param vector A vector.
 * @param reducer A reducer function.
 * @param initialValue The initial value of the accumulator.
 * @param context The context to be given to `reducer`.
 * @return The final value of the accumulator, or NULL on user-code failure.
 */
void *c11v_reduce_ctx(c11Vector *vector,
                      void *(*reducer)(void *elmt, void *acc, void *ctx),
                      void *initialValue, void *context);

#endif

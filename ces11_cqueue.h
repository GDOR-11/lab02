// Arquivo: ces11_cqueue.h
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11CQUEUE_H
#define CES11CQUEUE_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A linear data structure in which you can add (push) and remove (pop)
 *        elements only at fixed opposite ends (called the back and the front,
 *        respectively), and inspect both ends.
 */
typedef struct c11Queue c11Queue;

/**
 * @brief Initializes a c11Queue, returning a pointer to it.
 * @param element_size The size of the elements to be stored in the queue.
 * @return A pointer to the queue, or NULL if memory allocation failed.
 */
c11Queue *c11Queue_init(size_t element_size);

/**
 * @brief Deallocates a c11Queue.
 * @param queue The queue to deallocate.
 */
void c11Queue_free(c11Queue *queue);

/**
 * @brief Verifies whether a c11Queue is empty.
 * @param queue The queue to be verified.
 * @return A boolean indicating if the queue is empty or not.
 */
bool c11Queue_isEmpty(c11Queue *queue);

/**
 * @brief Returns a pointer to the front of a non-empty (!) queue.
 *
 * Calling this function on an empty queue results in UB.
 * The returned pointer has no ownership of its data (a.k.a. deallocating it
 * results in a double free), and, for the lifetime of the pointer (a.k.a. for
 * as long as you are using it), you must not modify the queue in any way. If
 * you do, the pointer may become invalid, resulting in a segmentation fault.
 *
 * @param queue The queue whose front will be returned.
 * @return A pointer to the front of the queue.
 */
void *c11Queue_front(c11Queue *queue);

/**
 * @brief Returns a pointer to the back of a non-empty (!) queue.
 *
 * Calling this function on an empty queue results in UB.
 * The returned pointer has no ownership of its data (a.k.a. deallocating it
 * results in a double free), and, for the lifetime of the pointer (a.k.a. for
 * as long as you are using it), you must not modify the queue in any way. If
 * you do, the pointer may become invalid, resulting in a segmentation fault.
 *
 * @param queue The queue whose back will be returned.
 * @return A pointer to the back of the queue.
 */
void *c11Queue_back(c11Queue *queue);

/**
 * @brief Returns a copy of the front of a non-empty (!) queue.
 *
 * Calling this function on an empty queue results in UB.
 * The returned pointer owns the returned data, so forgetting to deallocate it
 * will result in a memory leak. If memory allocation for the copy failed, this
 * function returns NULL.
 *
 * @param queue The queue whose front will be returned.
 * @return A pointer to the front of the queue.
 */
void *c11Queue_frontCopy(c11Queue *queue);

/**
 * @brief Returns a copy of the back of a non-empty (!) queue.
 *
 * Calling this function on an empty queue results in UB.
 * The returned pointer owns the returned data, so forgetting to deallocate it
 * will result in a memory leak. If memory allocation for the copy failed, this
 * function returns NULL.
 *
 * @param queue The queue whose back will be returned.
 * @return A pointer to the back of the queue.
 */
void *c11Queue_backCopy(c11Queue *queue);

/**
 * @brief Inserts an element into the back of the queue.
 *
 * The returned pointer has no ownership of its data (a.k.a. deallocating it
 * results in a double free), and, for the lifetime of the pointer (a.k.a. for
 * as long as you are using it), you must not modify the queue in any way. If
 * you do, the pointer may become invalid, resulting in a segmentation fault.
 *
 * If memory allocation for making space for the new element failed, this
 * function returns NULL and leaves the queue unaltered.
 *
 * @param queue The queue in which to insert the element.
 * @param element A pointer to the element to be inserted.
 * @return A pointer to the new back of the queue.
 */
void *c11Queue_push(c11Queue *queue, void *element);

/**
 * @brief Removes an element from the front of a non-empty (!) queue.
 *
 * Calling this function on an empty queue results in UB.
 *
 * @param queue The queue whose front will be popped.
 */
void c11Queue_pop(c11Queue *queue);

/**
 * @brief Removes an element from the front of a non-empty (!) queue.
 *
 * Calling this function on an empty queue results in UB.
 * This function is not more efficient than calling c11Queue_frontCopy and
 * c11Queue_pop, it exists only for convenience.
 * If space could not be allocated for the returned copy, NULL is returned and
 * the front of the queue is not removed.
 *
 * @param queue The queue whose front will be popped and returned.
 * @return The old front of the queue.
 */
void *c11Queue_popReturn(c11Queue *queue);

/**
 * @brief Executes a given function for each element of the queue in the same
 * order they would be popped, passing the return value of the previous call as
 * parameter to the current.
 *
 * The parameters to the function are a pointer to the current element and a
 * pointer to the current value of the accumulator. The pointer to the element
 * does not own its data, but the pointer to the accumulator and the returned
 * pointer may own their data.
 * More exactly, if `initialValue` points to the heap, both the accumulator
 * pointer and the returned pointer should own their data. Otherwise, neither of
 * them should own their data.
 *
 * This function can be used to modify the values in the queue by modifying the
 * data behind the pointer.
 *
 * @param queue The queue over which to iterate.
 * @param function The code to be executed for each element.
 * @param initialValue The initial value of the accumulator.
 * @return The final value of the accumulator.
 */
void *c11Queue_reduce(c11Queue *queue, void *(*function)(void *, void *),
                      void *initialValue);

typedef struct {
    bool success;
    void *finalValue;
} C11QFailsafeReduceResult;

/**
 * @brief Same as `c11Queue_reduce`, except this one accepts failure logic for
 *        the reducer function.
 *
 * Should the reducer return NULL, this function will return an unsuccessful
 * result with the last non-NULL value. Otherwise, it behaves exactly like
 * `c11Queue_reduce`, but with a more complicated return type.
 *
 * @param queue The queue over which to iterate.
 * @param function The code to be executed for each element.
 * @param initialValue The initial value of the accumulator.
 * @return A result with the final value of the accumulator.
 */
C11QFailsafeReduceResult
c11Queue_failsafeReduce(c11Queue *queue, void *(*function)(void *, void *),
                        void *initialValue);

/**
 * @brief Sorts the items in the queue, so that the smallest get popped first.
 * @param queue The queue to be sorted.
 * @param compare The comparison function, which should return true if a<b.
 */
void c11Queue_sort(c11Queue *queue, bool (*compare)(void *, void *));

#endif

// Arquivo: ces11_dlstack.h
//
// [CES-11] T30.4: Lab02
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11DLSTACK_H
#define CES11DLSTACK_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A linear data structure in which you can add (push), remove (pop) and
 *        inspect elements only at one of the ends (called the top).
 */
typedef struct c11Stack c11Stack;

/**
 * @brief Initializes a c11Stack on the heap.
 * @param element_size The size of the elements to be stored in the stack.
 * @return A pointer to the stack, or NULL on allocation failure.
 */
c11Stack *c11Stack_init(size_t element_size);

/**
 * @brief Deallocates a c11Stack and all of its elements in O(n).
 * @param stack The stack to deallocate.
 */
void c11Stack_free(c11Stack *stack);

/**
 * @brief Verifies whether the provided stack is empty.
 * @param stack The stack whose emptyness will be verified.
 * @return A boolean indicating if the stack is empty.
 */
bool c11Stack_isEmpty(c11Stack *stack);

/**
 * @brief Retrieves a pointer the top of a non-empty (!) stack.
 *
 * Calling this function on an empty stack results in UB.
 * The returned pointer has no ownership of its data (a.k.a. deallocating it
 * results in a double free), and, for the lifetime of the pointer (a.k.a. for
 * as long as you are using it), you must not modify the queue in any way. If
 * you do, the pointer may become invalid, resulting in a segmentation fault.
 *
 * @param stack The stack whose top will be retrieved.
 * @return A pointer to the element at the top of the stack.
 */
void *c11Stack_top(c11Stack *stack);

/**
 * @brief Retrieves a pointer to a copy of the top of a non-empty (!) stack.
 *
 * Calling this function on an empty stack results in UB.
 * The returned pointer has ownership of the data, so forgetting to free it will
 * result in a memory leak. On allocation error, this function returns NULL.
 *
 * @param stack The stack whose top will be retrieved.
 * @return A pointer to a copy of the element at the top of the stack.
 */
void *c11Stack_topCopy(c11Stack *stack);

/**
 * @brief Inserts an element at the top of the stack, transfering ownership.
 *
 * The pointer `element` must point to the heap, and ownership of the data will
 * be transfered to the stack, so attempting to free the pointer after invoking
 * this function will result in a double free. On allocation error, this
 * function returns false and leaves the stack unaltered.
 *
 * @param stack The stack in which the element will be inserted.
 * @param element The element to insert.
 * @return A boolean indicating whether memory allocation was successful.
 */
bool c11Stack_movePush(c11Stack *stack, void *element);

/**
 * @brief Inserts an element at the top of the stack, by copy.
 *
 * Differently than c11Stack_movePush, this function does not require the
 * pointer to point to the heap, and ownership of the data is not transfered to
 * the stack. In other words, if element points to the heap, you must free it
 * yourself, otherwise you will cause a memory leak. On allocation error, this
 * function returns false and leaves the stack unaltered.
 *
 * If possible, use c11Stack_movePush, as it avoids copying the provided element
 * into the data structure.
 *
 * @param stack The stack in which the element will be inserted.
 * @param element The element to insert.
 * @return A boolean indicating whether memory allocation was successful.
 */
bool c11Stack_push(c11Stack *stack, void *element);

/**
 * @brief Removes and deallocates the top of a non-empty (!) stack.
 *
 * Calling this function on an empty stack results in UB.
 *
 * @param stack The element whose top will be removed.
 */
void c11Stack_pop(c11Stack *stack);

/**
 * @brief Removes the top of a non-empty (!) stack, returning it.
 *
 * Calling this function on an empty stack results in UB.
 * This is more efficient than calling c11Stack_topCopy and c11Stack_pop, mainly
 * because it avoids copying the data. Do note that the returned pointer has
 * ownership of the data, so forgetting to free it will result in a memory leak.
 *
 * @param stack The stack whose top will be removed and returned.
 * @return The element at the old top of the stack.
 */
void *c11Stack_popReturn(c11Stack *stack);

/**
 * @brief Executes a given function for each element of the stack in the same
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
 * This function can be used to modify the values in the stack by modifying the
 * data behind the pointer.
 *
 * @param stack The stack over which to iterate.
 * @param function The code to be executed for each element.
 * @param initialValue The initial value of the accumulator.
 * @return The final value of the accumulator.
 */
void *c11Stack_reduce(c11Stack *stack, void *(*function)(void *, void *),
                      void *initialValue);

typedef struct {
    bool success;
    void *finalValue;
} C11SFailsafeReduceResult;

/**
 * @brief Same as `c11Stack_reduce`, except this one accepts failure logic for
 *        the reducer function.
 *
 * Should the reducer return NULL, this function will return an unsuccessful
 * result with the last non-NULL value. Otherwise, it behaves exactly like
 * `c11Stack_reduce`, but with a more complicated return type.
 *
 * @param stack The stack over which to iterate.
 * @param function The code to be executed for each element.
 * @param initialValue The initial value of the accumulator.
 * @return A result with the final value of the accumulator.
 */
C11SFailsafeReduceResult
c11Stack_failsafeReduce(c11Stack *stack, void *(*function)(void *, void *),
                        void *initialValue);

/**
 * @brief Sorts the items in the stack, so that the smallest get popped first.
 * @param stack The stack to be sorted.
 * @param compare The comparison function, which should return true if a<b.
 */
void c11Stack_sort(c11Stack *stack, bool (*compare)(void *, void *));

#endif

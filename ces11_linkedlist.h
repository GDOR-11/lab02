// Arquivo: ces11_linkedlist.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11LINKEDLIST_H
#define CES11LINKEDLIST_H

#include "deallocator.h"
#include <stdbool.h>
#include <stddef.h>

// node {{{

/**
 * @brief A node of a linked list.
 */
typedef struct c11LLNode c11LLNode;

/**
 * @brief Retrieves the element associated with an entry.
 * @param entry An entry.
 * @return A reference to the element associated with `entry`.
 */
void *c11ll_getData(c11LLNode **entry);

/**
 * @brieft Changs the element associated with an entry, returning the old one.
 *
 * `data` and the returned pointer are owning pointers iff `entry` belongs to an
 * owning list.
 *
 * @param entry An entry.
 * @param element The new element to be associated with `entry`.
 * @return The old element associated with `entry`.
 */
void *c11ll_setData(c11LLNode **entry, void *element);

/**
 * @brief Retrieves the entry pointed to by a given entry.
 * @param entry An entry.
 * @return The entry pointed to by `entry`, or NULL on its absence.
 */
c11LLNode **c11ll_nextEntry(c11LLNode **entry);

// }}}

/**
 * @brief A general purpose linear data structure in which insertion/removal is
 *        O(1) and iteration is O(n), but random access is O(n) as well.
 *
 * An "element" is a pointer value that is expected from the deallocator
 * provided at `c11ll_init`.
 *
 * An "entry" is a way to identify an element. You can think of it as what
 * indexes are for vectors: each element has a unique entry and vice-versa.
 * More specifically, an entry is a reference to the pointer in the linked list
 * that holds the node with a specific element. Therefore, its type is
 * `c11LLNode **`.
 *
 * An entry may be invalidated if itself (obviously) or its previous element is
 * deleted, and may be unexpectedly mutated if another element is inserted
 * immediately before it. Apart from these cases, entries will always keep
 * pointing to the same element.
 *
 * There exists the guarantee that a c11LinkedList will always represent a
 * well-formed finite list, as long as you only modify it through this library's
 * functions and do not directly mutate entries.
 */
typedef struct c11LinkedList c11LinkedList;

/**
 * @brief Creates a new empty linked list, returning NULL on allocation failure.
 *
 * `deallocator` may be NULL, in which case the elements will not be
 * deallocated. Use this to store references in the vector.
 *
 * The returned pointer must be deallocated using `c11ll_free`.
 *
 * @param deallocator The deallocator to use with the lists's elements.
 * @return An owning pointer to the linked list, or NULL on allocation failure.
 */
c11LinkedList *c11ll_init(Deallocator deallocator);

/**
 * @brief Deallocates a linked list.
 * @param list A linked list, or NULL (in which case nothing is done).
 */
void c11ll_free(c11LinkedList *list);

/**
 * @brief Returns the element deallocator of a linked list.
 * @param list A linked list.
 * @return The element deallocator of `list`.
 */
Deallocator c11ll_deallocator(c11LinkedList *list);

/**
 * @brief Retrieves the first entry of a non-empty linked list.
 * @param list A non-empty linked list.
 * @return The first entry of `list`, or NULL on its abscence.
 */
c11LLNode **c11ll_head(c11LinkedList *list);

/**
 * @brief Retrieves the first entry of a value in a linked list.
 *
 * This function performs byte-by-byte comparison on the first `element_size`
 * bytes of each value. If you wish to have a custom comparison function, use
 * `c11ll_find_ctx(list, cmp, val)` instead.
 *
 * @param list A linked list.
 * @param value A reference to a value.
 * @param element_size How many bytes to compare.
 * @return The first entry where `value` appears, if it does. Otherwise, NULL.
 */
c11LLNode **c11ll_entryOf(c11LinkedList *list, void *value,
                          size_t element_size);

/**
 * @brief Retrieves the first entry that satisfies a predicate in a linked list.
 * @param list A linked list.
 * @param predicate A predicate, which takes a reference to an element.
 * @return The first entry that satisfies `predicate`, if any. Otherwise, NULL.
 */
c11LLNode **c11ll_find(c11LinkedList *list, bool (*predicate)(void *element));

/**
 * @brief Retrieves the first entry that satisfies a predicate in a linked list.
 *
 * `predicate` takes as parameters a reference to an element and the `context`
 * reference.
 *
 * @param list A linked list.
 * @param predicate A predicate.
 * @param context The context to be given to `predicate`.
 * @return The first entry that satisfies `predicate`, if any. Otherwise, NULL.
 */
c11LLNode **c11ll_find_ctx(c11LinkedList *list,
                           bool (*predicate)(void *element, void *context),
                           void *context);

/**
 * @brief Inserts a new element before a given entry, preserving the order of
 *        all other entries in the given linked list.
 *
 * On allocation error, `list` and `entry` aren't modified and NULL is returned.
 * Otherwise, the returned value is guaranteed to be equal to `entry`, pointing
 * to the new element.
 *
 * @param list A linked list.
 * @param entry An entry in `list`.
 * @param element An element.
 * @return The entry of the new node, or NULL on allocation failure.
 */
c11LLNode **c11ll_insertBefore(c11LinkedList *list, c11LLNode **entry,
                               void *element);

/**
 * @brief Inserts a new element after a given entry, preserving the order of
 *        all other elements in the given linked list.
 *
 * On allocation error, `list` and `entry` aren't modified and NULL is returned.
 *
 * @param list A linked list.
 * @param entry An entry in `list`.
 * @param element An element.
 * @return The entry of the new node, or NULL on allocation failure.
 */
c11LLNode **c11ll_insertAfter(c11LinkedList *list, c11LLNode **entry,
                              void *element);

/**
 * @brief Removes an element from a linked list, preserving the order of all
 *        other elements in the list.
 *
 * After calling this function, `entry` will point to the next node or, if it
 * doesn't exist, to NULL.
 *
 * @param list A linked list.
 * @param entry An entry in `list`.
 * @return The element which used to be in `entry`.
 */
void *c11ll_remove(c11LinkedList *list, c11LLNode **entry);

/**
 * @brief Removes an element from a linked list, preserving the order of all
 *        other elements in the list.
 *
 * After calling this function, `entry` will point to the next node or, if it
 * doesn't exist, to NULL.
 *
 * @param list A linked list.
 * @param entry An entry in `list`.
 */
void c11ll_delete(c11LinkedList *list, c11LLNode **entry);

/**
 * @brief Inserts a new element at the beggining of a linked list, preserving
 *        the order of all other elements in the list.
 *
 * On allocation error, `list` isn't modified and NULL is returned.
 *
 * @param list A linked list.
 * @param element An element.
 * @return The entry at the new head of `list`, or NULL on allocation failure.
 */
c11LLNode **c11ll_push(c11LinkedList *list, void *element);

/**
 * @brief Removes the first element of a linked list, preserving the order of
 *        all other elements in it.
 * @param list A linked list.
 * @return The element at the old head of `list`.
 */
void *c11ll_raissaMaria(c11LinkedList *list);

/**
 * @brief Removes the first element of a linked list, preserving the order of
 *        all other elements in it.
 * @param list A linked list.
 */
void c11ll_killRaissaMaria(c11LinkedList *list);

/**
 * @brief Executes a function for each element of a linked list, passing the
 *        return value of the previous element as parameter to the current.
 *
 * `reducer` takes as parameters a reference to the current element and a
 * pointer to the current value of the acucmulator. The deallocation semantics
 * of `initialValue`, `acc` and the returned value are up to you to decide, but
 * you must be consistent with your choices.
 *
 * If you decide `reducer` can return a reference to `*elmt`, then, for the
 * lifetime of the returned reference:
 * - if `list` is an owning list, it is borrowed.
 * - if `list` is a reference list, the owner of its pointee is borrowed.
 *
 * This function can be used to modify `list` through the `elmt` reference given
 * to `reducer`.
 *
 * This function immediately returns NULL iff `initialValue` is NULL or, at any
 * point, `reducer` returns NULL. These are considered user-code failure and
 * handled for convenience.
 *
 * @param list A linked list.
 * @param reducer A reducer function.
 * @param initialValue The initial value of the accumulator.
 * @return The final value of the accumulator, or NULL on user-code failure.
 */
void *c11ll_reduce(c11LinkedList *list, void *(*reducer)(void *elmt, void *acc),
                   void *initialValue);

/**
 * @brief Executes a function for each element of a linked list, passing the
 *        return value of the previous element as parameter to the current.
 *
 * This function is identical to `c11ll_reduce`, except for the fact that there
 * is an extra parameter, `context`: a reference that is passed to `reducer` and
 * should not be modified by it (not because of any technical reason, it's just
 * stupid to do so, although it is to be expected from emacs users).
 *
 * @param list A linked list.
 * @param reducer A reducer function.
 * @param initialValue The initial valur of the accumulator.
 * @param context The context to be given to `reducer`.
 * @return The final value of the accumulator, or NULL on user-code failure.
 */
void *c11ll_reduce_ctx(c11LinkedList *list,
                       void *(*reducer)(void *elmt, void *acc, void *ctx),
                       void *initialValue, void *context);

#endif

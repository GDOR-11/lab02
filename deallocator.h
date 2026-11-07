// Arquivo: deallocator.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef DEALLOCATOR_H
#define DEALLOCATOR_H

#include "closure.h"
#include <assert.h>
#include <stddef.h>

/**
 * @brief A closure specifying how (or whether) to deallocate the data behind a
 *        specific type of object.
 *
 * The closure must take a single standard parameter of type `void *`, and
 * return NULL. Alternatively, the closure may also be a null closure, in which
 * case invoking `callDeallocator` simply does nothing.
 */
typedef Closure Deallocator;

/**
 * @brief Deallocates an element using a dedicated deallocator.
 * @param deallocator A deallocator.
 * @param object A pointer to an object of the type `deallocator` deallocates.
 */
static inline void callDeallocator(Deallocator deallocator, void *object) {
    if (deallocator.function == NULL)
        return;
    callClosure(deallocator, void (*)(void *), void (*)(void *, void *),
                object);
}

#endif

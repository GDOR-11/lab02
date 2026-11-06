// Arquivo: deallocator.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef DEALLOCATOR_H
#define DEALLOCATOR_H

#include <assert.h>
#include <stddef.h>

// If only C had rust-like enums...
// pub enum Deallocator {
//     Contextful(struct {
//          void (*function)(void *element, void *context),
//          void *context,
//     }),
//     Contextless(void (*function)(void *element)),
// }

/**
 * @brief Instructions on how (or whether) to deallocate the data behind a
 *        specific type of object.
 *
 * A deallocator can be contextless (takes as its single parameter the element
 * to deallocate) or contextful (takes as parameters the element to deallocate
 * and the context it stores).
 * A contextless deallocator may be null (it does nothing). A contextful
 * deallocator must be non-null.
 *
 * It is not recommended to manipulate this struct's fields directly. Instead,
 * use the inline functions provided in this library.
 // */
typedef struct Deallocator {
    // invariants:
    // - if `contextful == true`, then `variant.contextful` holds valid non-NULL
    //   references and the deallocator is contextful.
    // - if `contextful == false` and `cariant.contextless != NULL`, then it is
    //   a valid function pointer and the deallocator is contextless.
    // - if `contextful == false` and `cariant.contextless == NULL`, then the
    //   deallocator is null.
    bool contextful;
    union {
        void (*contextless)(void *element);
        struct {
            void (*function)(void *element, void *context);
            void *context;
        } contextful;
    } variant;
} Deallocator;

/**
 * @brief Creates a new contextless deallocator.
 * @param deallocator A deallocator function, or NULL for a null deallocator.
 * @return `deallocator`'s respective deallocator.
 */
static inline Deallocator _contextlessDeallocator(void (*deallocator)(void *element)) {
    return (Deallocator){.contextful = false,
                         .variant = {.contextless = deallocator}};
}

/**
 * @brief Creates a new contextful deallocator.
 * @param deallocator A deallocator function.
 * @param context The deallocator's context. Must be a reference.
 * @return `deallocator`'s respective deallocator.
 */
static inline Deallocator _contextfulDeallocator(void (*deallocator)(void *element,
                                                             void *context),
                                         void *context) {
    assert(deallocator != NULL && context != NULL);
    return (Deallocator){.contextful = true,
                         .variant = {.contextful = {.function = deallocator,
                                                    .context = context}}};
}

/**
 * @brief Convenience macro to crete a deallocator of any type.
 * @param deallocator The deallocator function, or NULL for a null deallocator.
 * @param ... The context to be passed to `deallocator`, if any.
 * @return `deallocator`'s respective deallocator.
 */
#define createDeallocator(deallocator, ...)                                    \
    (_Generic((deallocator),                                                   \
         void *: contextlessDeallocator((deallocator)),                        \
         void (*)(void *): contextlessDeallocator((deallocator)),              \
         void (*)(void *, void *): contextfulDeallocator((deallocator),        \
                                                         __VA_ARGS__)))

/**
 * @brief Deallocates an element using a dedicated deallocator.
 * @param deallocator A deallocator.
 * @param object A pointer to an object of the type `deallocator` deallocates.
 */
static inline void callDeallocator(Deallocator deallocator, void *object) {
    if (deallocator.contextful)
        deallocator.variant.contextful.function(
            object, deallocator.variant.contextful.context);
    else if (deallocator.variant.contextless != NULL)
        deallocator.variant.contextless(object);
}

#endif

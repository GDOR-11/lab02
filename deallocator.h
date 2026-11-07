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
static inline Deallocator
_contextlessDeallocator(void (*deallocator)(void *element)) {
    return (Deallocator){.contextful = false,
                         .variant = {.contextless = deallocator}};
}

/**
 * @brief Creates a new contextful deallocator.
 *
 * `context` must be a reference with a longer lifetime than the returned
 * deallocator.
 *
 * @param deallocator A deallocator function.
 * @param context The deallocator's context.
 * @return `deallocator`'s respective deallocator.
 */
static inline Deallocator
_contextfulDeallocator(void (*deallocator)(void *element, void *context),
                       void *context) {
    assert(deallocator != NULL && context != NULL);
    return (Deallocator){.contextful = true,
                         .variant = {.contextful = {.function = deallocator,
                                                    .context = context}}};
}

#define _FIRST_ARG(x, ...) (x)

/**
 * @brief Convenience macro to crete a deallocator of any type.
 *
 * The deallocation function must either be NULL, of type `void (*)(void *)` or
 * of type `void (*)(void *, void *)`. Most functions other than free will have
 * to be coerced into the `void *` parameter types.
 *
 * The context must be a reference with a longer lifetime than the returned
 * deallocator.
 *
 * @param ... The deallocator function and, if appropriate, its context.
 * @return `deallocator`'s respective deallocator.
 */
#define createDeallocator(...)                                                 \
    (_Generic(_FIRST_ARG(__VA_ARGS__),                                         \
         void *: _contextlessDeallocator,                                      \
         void (*)(void *): _contextlessDeallocator,                            \
         void (*)(void *, void *): _contextfulDeallocator)(__VA_ARGS__))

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

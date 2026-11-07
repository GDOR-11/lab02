// Arquivo: lambda.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CLOSURE_H
#define CLOSURE_H

/**
 * @brief A function pointer with optional context.
 *
 * `function` may be NULL, in which case this closure is called a null closure.
 * It is undefined behavior to call a null closure.
 */
typedef struct Closure {
    void (*function)(void);
    void *context;
} Closure;

/**
 * @brief Creates a closure.
 *
 * `fun` must have at least one "standard" parameter. If `ctx` is non-NULL,
 * besides its standard parameters, `fun` must have one last parameter of type
 * `void *` which receives the value of the context.
 *
 * The reference `ctx` must have a lifetime larger than this closure's.
 *
 * @param fun A function pointer.
 * @param ctx A reference to the context.
 * @return The closure defined by `fun` and `ctx`.
 */
#define createClosure(fun, ctx)                                                \
    ((Closure){.function = (void (*)(void))(fun), .context = (ctx)})

/**
 * @brief Executes a closure.
 *
 * Unfortunately, because of macros' limitations, it isn't possible to get rid
 * of verboseness here.
 *
 * `contextfulType` must be exactly the same as `contextlessType`, except for
 * the presence of a single extra `void *` argument representing the context.
 * The standard arguments provided must match `contextfulType` and
 * `contextlessType`.
 *
 * @param closure A closure.
 * @param contextlessType The type of contextless function pointer expeted.
 * @param contextfulType The type of contextful function pointer expected.
 * @param ... The standard arguments.
 */
#define callClosure(closure, contextlessType, contextfulType, ...)             \
    ((closure).context == NULL                                                 \
         ? ((contextlessType)(closure).function)(__VA_ARGS__)                  \
         : ((contextfulType)(closure).function)(__VA_ARGS__,                   \
                                                (closure).context))

#endif

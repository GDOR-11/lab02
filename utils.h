// Arquivo: utils.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

// A macro used to signalize to GCC and Clang that a function accepts
// printf-like arguments (doing nothing if another compiler is used).
#if defined(__GNUC__) || defined(__clang__)
#define PRINTF_LIKE(fmt, args) __attribute__((format(printf, fmt, args)))
#else
#define PRINTF_LIKE(fmt, args)
#endif

// A macro used to turn the value of another macro into a literal string.
#define __STRINGIFY(x) #x
#define STRINGIFY(x) __STRINGIFY(x)

/**
 * @brief Returns a string with what printf would print into stdout.
 *
 * The returned pointer has ownership of its data, so forgetting to free it will
 * result in a memory leak. On allocation error, this function returns NULL.
 *
 * @param fmt The format string, followed by its respective parameters.
 * @return The string, or NULL on allocation error.
 */
char *saprintf(char *fmt, ...) PRINTF_LIKE(1, 2);

/**
 * @brief Appends what printf would print into stdout to a string.
 *
 * The returned pointer has ownership of its data, and the given value to str is
 * (potentially) freed. On allocation error, str is not freed and NULL is
 * returned.
 *
 * @param str The string which will be appended.
 * @param fmt The format string, followed by its respective parameters.
 * @return The new string, or NULL on allocation error.
 */
char *srprintf(char *str, char *fmt, ...) PRINTF_LIKE(2, 3);

/**
 * @brief Creates an owning copy of the source pointer without taking ownership.
 *
 * the returned pointer may be freed using `free`, unless you decide to transfer
 * the returned pointer may be freed using `free`, unless you decide to transfer
 * ownership of other data to it, in which case it is your responsability to
 * know how to handle memory deallocation.
 *
 * ownership of other data to it, in which case it is your responsability to
 * know how to handle memory deallocation.
 *
 * @param source A pointer to the source data.
 * @param size The size of the pointed data.
 * @return A copy of source.
 */
void *createCopy(void *source, size_t size);

/**
 * @brief Creates a non-owning pointer to the given data.
 *
 * The created reference lives in the stack, and, as such, each place where this
 * appears in the code gets its own reference which is freed at the end of
 * scope. As such, if you call this macro in a loop, for example, instead of
 * creating N references, you will only mutate the same one N times.
 *
 * @param source Any expression.
 * @param type The type of source (doesn't work for some complex types).
 * @return A non-owning pointer to an auto-deallocated copy of the given source.
 */
#define createReference(source, type) ((type *)(type[]){(type)(source)})

/**
 * @brief Creates an owning pointer to the given data.
 *
 * the returned pointer may be freed using `free`, unless you decide to transfer
 * ownership of other data to it, in which case it is your responsability to
 * know how to handle memory deallocation.
 *
 * @param source Any expression.
 * @param type The type of source (doesn't work for some complex types).
 * @return An owning pointer to a copy of source (or NULL on allocation error).
 */
#define createBox(source, type)                                                \
    (createCopy(createReference(source, type), sizeof(type)))

#endif

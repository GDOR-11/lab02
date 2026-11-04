// Arquivo: utils.h
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef UTILS_H
#define UTILS_H

// A macro used to signialize to GCC and Clang that a function accepts
// printf-like arguments (doing nothing if another compiler is used).
#if defined(__GNUC__) || defined(__clang__)
#define PRINTF_LIKE(fmt, args) __attribute__((format(printf, fmt, args)))
#else
#define PRINTF_LIKE(fmt, args)
#endif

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

// A macro used to turn the value of another macro into a literal string.
#define __STRINGIFY(x) #x
#define STRINGIFY(x) __STRINGIFY(x)

#endif

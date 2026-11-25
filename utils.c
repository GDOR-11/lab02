// Arquivo: utils.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// just to be clear, sa = string allocation
char *saprintf(char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);

    int len = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);

    char *str = malloc((len + 1) * sizeof(char));
    if (str == NULL)
        return NULL;

    va_start(ap, fmt);
    vsnprintf(str, len + 1, fmt, ap);
    va_end(ap);

    return str;
}

char *srprintf(char *str, char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);

    int len = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);

    str = realloc(str, strlen(str) + len + 1);
    if (str == NULL)
        return NULL;

    va_start(ap, fmt);
    vsnprintf(str + strlen(str), len + 1, fmt, ap);
    va_end(ap);

    return str;
}

void *createCopy(void *source, size_t size) {
    void *copy = malloc(size);
    if (copy != NULL)
        memcpy(copy, source, size);
    return copy;
}

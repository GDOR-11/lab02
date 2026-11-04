// Arquivo: ces11_bst.h
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11BST_H
#define CES11BST_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A data structure which allows you to create, retrieve, update and
 *        delete elements via unique keys of a sortable type, all in O(log n)
 *        comparisons.
 */
typedef struct c11Map c11Map;

/**
 * @brief Initializes a c11Map, returning a pointer to it.
 *
 * The compare function can be NULL, in which case the default comparison will
 * be used, which defines a<b iff the most significant different byte i exists
 * and satisfies a[i]<b[i] (therefore, this comparison depends on endianness).
 *
 * @param key_size The size of the keys.
 * @param element_size The size of the elements.
 * @param compare The comparison function between keys, which should return true
 *        if keyA < keyB.
 * @return A pointer to the map, or NULL if memory allocation failed.
 */
c11Map *c11Map_init(size_t key_size, size_t element_size,
                    bool (*compare)(void *keyA, void *keyB));

/**
 * @brief Deallocates a c11Map.
 * @param map The map to deallocate.
 */
void c11Map_free(c11Map *map);

/**
 * @brief Verifies wether a c11Map is empty.
 * @param map The map to be verified.
 * @return A boolean indicating if the map is empty or not.
 */
bool c11Map_isEmpty(c11Map *map);

#endif

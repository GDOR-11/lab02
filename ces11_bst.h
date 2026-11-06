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
 * @param compare The comparison function between keys, which should return an
 *        int whose sign indicates the order (negative iff keyA<keyB).
 * @return A pointer to the map, or NULL if memory allocation failed.
 */
c11Map *c11Map_init(size_t key_size, size_t element_size,
                    int (*compare)(void *keyA, void *keyB));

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

/**
 * @brief Returns a non-owning pointer to the element identified by key.
 *
 * The returned pointer can be used for editing the key's value in the map.
 *
 * For the lifetime of the returned pointer, you should not edit the given map,
 * as it is borrowed by the pointer.
 *
 * @param map The map in which the value resides.
 * @param key A non-owning pointer to the key.
 * @return A non-owning pointer to the element, or NULL if it doesn't exist.
 */
void *c11Map_get(c11Map *map, void *key);

/**
 * @brief Returns a non-owning pointer to the element identified by key, setting
 *        it to value if it doesn't exist.
 *
 * The returned pointer can be used for editing the key's value in the map.
 *
 * For the lifetime of the returned pointer, you should not edit the given map,
 * as it is borrowed by the pointer.
 *
 * This function doesn't do anything and returns NULL on the following scenarios
 * (all considered allocation errors):
 * - either key or value are NULL.
 * - a new node must be created but allocation failed.
 * If these do not happen, a valid pointer is returned.
 *
 * @param map The map in which the value (may) reside.
 * @param key An owning pointer to the key.
 * @param value AN owning pointer to the fallback value.
 * @return A non-owning pointer to the element, or NULL on allocation error.
 */
void *c11Map_getOrSet(c11Map *map, void *key, void *value);

/**
 * @brief Creates a key-value pair, or updates it if the key already exists.
 *
 * This function doesn't do anything and returns false on the following
 * scenarios (all considered allocation errors):
 * - either key or value are NULL.
 * - a new node must be created but allocation failed.
 * If these do not happen, true is returned.
 *
 * @param map The map in which to insert the key-value pair.
 * @param key An owning pointer to the key.
 * @param value An owning pointer to the desired value.
 * @return A boolean indicating whether memory allocation was successful.
 */
bool c11Map_set(c11Map *map, void *key, void *value);

/**
 * @brief Creates a key-value pair, or updates it with func.
 *
 * func should take ownership of its parameter and return an owning pointer.
 *
 * This function doesn't do anything and returns false on the following
 * scenarios (all considered allocation errors):
 * - either key or value are NULL.
 * - func is called and returns NULL.
 * - a new node must be created but allocation failed.
 * If these do not happen, true is returned.
 *
 * @param map The map in which the value at key will be updated.
 * @param key An owning pointer to the key.
 * @param func The function applied to the element, if it exists.
 * @param value An owning pointer to the desired fallback value.
 * @return A boolean indicating whether memory allocation was successful.
 */
bool c11Map_mapOrSet(c11Map *map, void *key, void *(*func)(void *elmt),
                     void *value);

/**
 * @brief Deletes a key from a map, returning the old value.
 * @param map The map in which to delete the key.
 * @param key A non-owning pointer to the key.
 * @return An owning pointer to the old value, or NULL if it didn't exist.
 */
void *c11Map_remove(c11Map *map, void *key);

/**
 * @brief Executes a given function for each key-value pair in the map, passing
 * through the map's internal structure in pre-order, using the return value of
 * the previous call as parameter to the current.
 *
 * The parameters to the reducer are a non-owning pointer to the current key and
 * element, and a pointer to the current value of the accumulator. The
 * accumulator and the returned value should have the same ownership as the
 * given initial value (in other words, either all of them have ownership or
 * none of them).
 *
 * The reducer may return NULL to signalise allocation failure. In that case,
 * remember to free the given accumulator.
 *
 * This function can be used to modify the values in the map by modifying the
 * data behind value. Modifying the data in key leads to UB, don't do that.
 *
 * If the given initialValue is NULL, this function immediately returns NULL,
 * considering that an allocation failure happened.
 *
 * @param map The map over which to iterate.
 * @param reducer The code to be executed for each element.
 * @param initialValue The initial value of the accumulator.
 * @return The final value of the accumulator, or NULL on allocation failure.
 */
void *c11Map_reduce(c11Map *map,
                    void *(*reducer)(void *key, void *elmt, void *acc),
                    void *initialValue);

#endif

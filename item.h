// Arquivo: item.h
//
// [CES-11] T30.4: Lab02
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef ITEM_H
#define ITEM_H

#include <stdbool.h>
#include <stdio.h>

#define MAX_ITEM_NAME_LEN 31

/**
 * @brief An enum which describes the type of an item.
 */
typedef enum { WEAPON, TREASURE } ItemType;

/**
 * @brief A struct which holds all the information of an item. May be
 *        uninitialized (a.k.a. all fields are zero)
 */
typedef struct {
    ItemType type;
    char name[MAX_ITEM_NAME_LEN + 1];
    /** -1 if type != TREASURE */
    int value;
    /** -1 if type != WEAPON */
    int durability;
} Item;

/**
 * @brief A struct which specifies the result of a readItem invocation.
 *
 * Success is false on a parsing error, and true otherwise.
 * If success is true, item is the read value from the file, and undefined
 * otherwise.
 */
typedef struct {
    bool success;
    Item item;
} ReadItemResult;

/**
 * @brief Reads an item out of a file. If a parsing error happens, the file
 *        position indicator of the given file will remain unaltered.
 *
 * If an error happens and the file does not support seeking, this function will
 * panic (a.k.a. print information into stderr and exit with EXIT_FAILURE).
 *
 * @param file The file from which the item will be parsed.
 * @return The result of the invocation.
 */
ReadItemResult readItem(FILE *file);

/**
 * @brief Converts an item into an user-readable string. Returns NULL on
 *        allocation failure.
 *
 * The returned pointer has ownership of its data, so you must manually free it
 * yourself in order to not cause a memory leak.
 *
 * @param item The item to be converted into a string.
 * @return The string which represents the item, or NULL on allocation failure.
 */
char *itemToStr(Item item);

#endif

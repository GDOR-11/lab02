// Arquivo: item.c
//
// [CES-11] T30.4: Lab03
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "item.h"
#include "utils.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Convenience function that seeks back into original_offset and returns
 *        failure.
 *
 * If seeking was impossible, this function prints an error message (which is
 * specific to readItem) to stderr and exits with EXIT_FAILURE.
 *
 * @param file The file which should be seeked.
 * @param original_offset The original file position indicator.
 */
static ReadItemResult readItemError(FILE *file, long original_offset) {
    if (original_offset == -1 || fseek(file, original_offset, SEEK_SET) == -1) {
        fprintf(stderr,
                "A parsing error happened during readItem "
                "and the given stream did not support seeking. (%s)\n",
                strerror(errno));

        exit(EXIT_FAILURE);
    }
    return (ReadItemResult){.success = false};
}

ReadItemResult readItem(FILE *file) {
    long offset = ftell(file);

    fscanf(file, " ");

    int ch = fgetc(file);
    if (ch != '{')
        return readItemError(file, offset);

    Item item;

    if (fscanf(file, "%d", (int *)&item.type) != 1) {
        if (fgetc(file) != '}')
            return readItemError(file, offset);

        memset(&item, 0, sizeof(Item));
        return (ReadItemResult){true, item};
    }

    if (fscanf(file, " %" STRINGIFY(MAX_ITEM_NAME_LEN) "s", item.name) != 1)
        return readItemError(file, offset);

    if (fscanf(file, "%d%d", &item.value, &item.durability) != 2)
        return readItemError(file, offset);

    if (fgetc(file) != '}')
        return readItemError(file, offset);

    return (ReadItemResult){true, item};
}

[[maybe_unused]] static char *itemTypeToStr(ItemType type) {
    char *str = malloc(9 * sizeof(char));
    if (str == NULL)
        return NULL;

    if (type == WEAPON)
        return strcpy(str, "WEAPON");
    if (type == TREASURE)
        return strcpy(str, "TREASURE");

    return NULL;
}

// yes, I invented some logic, the requirements only specified the output for
// weapons.
char *itemToStr(Item item) {
    // since item->value and item->durability can't be simultaneously different
    // than -1, if they're both 0 the item is uninitialized.
    if (item.value == 0 && item.durability == 0) {
        char *str = malloc(3 * sizeof(char));
        if (str == NULL)
            return NULL;

        strcpy(str, "[]");
        return str;
    }

    int numericalValue = item.type == WEAPON ? item.durability : item.value;
    char *str = saprintf("[%d, %s]", numericalValue, item.name);
    return str;
}

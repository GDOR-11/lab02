// Arquivo: npc.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "npc.h"
#include "utils.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief A struct which specifies the result of a readNpcType invocation.
 *
 * Success is false on a parsing error, and true otherwise.
 * If success is true, type is the read value from the file, and undefined
 * otherwise.
 */
typedef struct {
    bool success;
    NpcType type;
} ReadNpcTypeResult;

/**
 * @brief Convenience function that seeks back into original_offset and returns
 *        failure.
 *
 * If seeking was impossible, this function prints an error message (which is
 * specific to ReadNpcType) to stderr and exits with exit_failure.
 *
 * @param file The file which should be seeked.
 * @param original_offset The original file position indicator.
 */
static ReadNpcTypeResult readNpcTypeError(FILE *file, long original_offset) {
    if (original_offset == -1 || fseek(file, original_offset, SEEK_SET) == -1) {
        fprintf(stderr,
                "A parsing error happened during readNpcType "
                "(which was likely called from readNpc) "
                "and the given stream did not support seeking. (%s)",
                strerror(errno));

        exit(EXIT_FAILURE);
    }
    return (ReadNpcTypeResult){.success = false};
}

/**
 * @brief Reads an npc type out of a file. If a parsing error happens, the file
 *        position indicator of the given file will remain unaltered.
 *
 * If an error happens and the file does not support seeking, this function will
 * panic (a.k.a. print information into stderr and exit with EXIT_FAILURE).
 *
 * @param file The file from which the npc type will be parsed.
 * @return The result of the invocation.
 */
static ReadNpcTypeResult readNpcType(FILE *file) {
    long offset = ftell(file);

    char s[9];
    if (fscanf(file, " %8s", s) != 1)
        return readNpcTypeError(file, offset);

    if (strcmp(s, "MONSTER") == 0)
        return (ReadNpcTypeResult){true, MONSTER};
    if (strcmp(s, "MERCHANT") == 0)
        return (ReadNpcTypeResult){true, MERCHANT};
    if (strcmp(s, "VILLAGER") == 0)
        return (ReadNpcTypeResult){true, VILLAGER};

    return readNpcTypeError(file, offset);
}

/**
 * @brief Converts an npc type into an user-readable string. Returns NULL on
 *        allocation failure.
 *
 * The returned pointer has ownership of its data, so you must manually free it
 * yourself in order to not cause a memory leak.
 *
 * @param type The npc type to be converted into a string.
 * @return The string which represents the type, or NULL on allocation failure.
 */
static char *npcTypeToStr(NpcType type) {

    char *str = malloc(9 * sizeof(char));
    if (str == NULL)
        return NULL;

    if (type == MONSTER)
        return strcpy(str, "MONSTER");
    if (type == MERCHANT)
        return strcpy(str, "MERCHANT");
    if (type == VILLAGER)
        return strcpy(str, "VILLAGER");

    return NULL;
}

/**
 * @brief Convenience function that seeks back into original_offset and returns
 *        failure.
 *
 * If seeking was impossible, this function prints an error message (which is
 * specific to readNpcError) to stderr and exits with exit_failure.
 *
 * @param file The file which should be seeked.
 * @param original_offset The original file position indicator.
 */
static ReadNpcResult readNpcError(FILE *file, long original_offset) {
    if (original_offset == -1 || fseek(file, original_offset, SEEK_SET) == -1) {
        fprintf(stderr,
                "A parsing error happened during readNpc "
                "and the given stream did not support seeking. (%s)",
                strerror(errno));

        exit(EXIT_FAILURE);
    }
    return (ReadNpcResult){.success = false};
}

/**
 * @brief Reads an npc out of a file. If a parsing error happens, the file
 *        position indicator of the given file will remain unaltered.
 *
 * If an error happens and the file does not support seeking, this function will
 * panic (a.k.a. print information into stderr and exit with EXIT_FAILURE).
 *
 * @param file The file from which the npc will be parsed.
 * @return The result of the invocation.
 */
ReadNpcResult readNpc(FILE *file) {
    long offset = ftell(file);

    Npc npc;

    ReadNpcTypeResult npcTypeResult = readNpcType(file);
    if (!npcTypeResult.success)
        return readNpcError(file, offset);
    npc.type = npcTypeResult.type;

    if (fscanf(file, " %" STRINGIFY(MAX_NPC_NAME_LEN) "s", npc.name) != 1)
        return readNpcError(file, offset);

    if (fscanf(file, "%d%f", &npc.hp, &npc.tradeRate) != 2)
        return readNpcError(file, offset);

    ReadItemResult itemResult = readItem(file);
    if (!itemResult.success)
        return readNpcError(file, offset);
    npc.loot = itemResult.item;

    return (ReadNpcResult){true, npc};
}

/**
 * @brief Converts an npc into an user-readable string. Returns NULL on
 *        allocation failure.
 *
 * The returned pointer has ownership of its data, so you must manually free it
 * yourself in order to not cause a memory leak.
 *
 * @param type The npc to be converted into a string.
 * @return The string which represents the npc, or NULL on allocation failure.
 */
char *npcToStr(Npc npc) {
    char *itemStr = itemToStr(npc.loot);
    if (itemStr == NULL)
        return NULL;

    char *npcTypeStr = npcTypeToStr(npc.type);
    if (npcTypeStr == NULL) {
        free(itemStr);
        return NULL;
    }

    char *str = saprintf("%s %s %d %g %s", npcTypeStr, npc.name, npc.hp,
                         npc.tradeRate, itemStr);

    free(itemStr);
    free(npcTypeStr);

    return str;
}

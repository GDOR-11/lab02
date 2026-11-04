// Arquivo: npc.h
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef NPC_H
#define NPC_H

#include "item.h"

#define MAX_NPC_NAME_LEN 31

/**
 * @brief An enum with all types of NPC currently in the game.
 */
typedef enum { MONSTER, MERCHANT, VILLAGER } NpcType;

/**
 * A struct which holds all the information of an item.
 */
typedef struct {
    NpcType type;
    char name[MAX_NPC_NAME_LEN + 1];
    int hp;          // -1 if type != MONSTER
    float tradeRate; // -1 if type != MERCHANT
    Item loot;       // empty if type != MONSTER
} Npc;

/**
 * @brief A struct which specifies the result of a readNpc invocation.
 *
 * Success is false on a parsing error, and true otherwise.
 * Iff success is true, npc is the read value from the file.
 */
typedef struct {
    bool success;
    Npc npc;
} ReadNpcResult;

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
ReadNpcResult readNpc(FILE *file);

/**
 * @brief Converts an npc into an user-readable string. Returns NULL on
 *        allocation failure.
 *
 * The returned pointer has ownership of its data, so you must manually free it
 * yourself in order to not cause a memory leak.
 *
 * @param item The item to be converted into a string.
 * @return The string which represents the item, or NULL on allocation failure.
 */
char *npcToStr(Npc npc);

#endif

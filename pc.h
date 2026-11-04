// Arquivo: pc.h
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef PC_H
#define PC_H

#include "ces11_cqueue.h"
#include "ces11_dlstack.h"
#include "item.h"

#define PC_MAX_NAME_LEN 31

/**
 * A struct which holds all the information of a playable character.
 */
typedef struct {
    char name[PC_MAX_NAME_LEN + 1];
    int coins;
    c11Queue *weapons;
    c11Stack *backpack;
} PC;

/**
 * @brief Creates a playable character, returning NULL on allocation failure.
 *
 * The returned value has ownership of its data, so do not forget to call
 * PC_free on it.
 *
 * @param name The name of the PC.
 * @return A pointer to the playable character.
 */
PC *PC_init(char *name);

/**
 * @brief Deallocates all the data owned by the given playable character, and
 *        the PC itself.
 * @param pc The PC to deallocate.
 */
void PC_free(PC *pc);

/**
 * @brief Converts a playable character into a user-readable string, returning
 *        NULL on allocation failure.
 * @param pc The playable character.
 * @return The user-readable string associated with the PC.
 */
char *PC_toStr(PC *pc);

/**
 * @brief Equips the given item into the given PC's inventory.
 *
 * If an allocation error should happen, this function will return false and
 * leave the given PC unaltered.
 *
 * @param pc The playable character which will equip the item.
 * @param item The item which will be equipped.
 * @return true A boolean indicating whether memory allocation was successful
 */
bool PC_equipItem(PC *pc, Item item);

/**
 * @brief Sorts the items in the PC's inventories.
 * @param pc The playble character whose inventories will be sorted.
 */
void PC_sortInventories(PC *pc);

/**
 * @brief Creates a user-readable string with all the weapons in the PC's
 *        inventory, returning NULL on allocation failure.
 * @param pc The playable character.
 * @return The user-readable string associated with the PC's weapons.
 */
char *PC_weaponsToStr(PC *pc);

#endif

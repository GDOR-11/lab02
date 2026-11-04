// Arquivo: pc.c
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "pc.h"
#include "ces11_cqueue.h"
#include "ces11_dlstack.h"
#include "item.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

PC *PC_init(char *name) {
    PC *pc = malloc(sizeof(PC));
    if (pc == NULL)
        return NULL;

    strncpy(pc->name, name, PC_MAX_NAME_LEN);
    pc->coins = 0;

    pc->weapons = c11Queue_init(sizeof(Item));
    pc->backpack = c11Stack_init(sizeof(Item));

    if (pc->weapons == NULL || pc->backpack == NULL) {
        if (pc->weapons != NULL)
            c11Queue_free(pc->weapons);
        if (pc->backpack != NULL)
            c11Stack_free(pc->backpack);

        free(pc);
        return NULL;
    }

    return pc;
}

void PC_free(PC *pc) {
    c11Queue_free(pc->weapons);
    c11Stack_free(pc->backpack);
    free(pc);
}

char *PC_toStr(PC *pc) {
    Item emptyItem;
    memset(&emptyItem, 0, sizeof(Item));

    Item topWeapon = c11Queue_isEmpty(pc->weapons)
                         ? emptyItem
                         : *(Item *)c11Queue_front(pc->weapons);
    Item topLoot = c11Stack_isEmpty(pc->backpack)
                       ? emptyItem
                       : *(Item *)c11Stack_top(pc->backpack);

    char *weapon = itemToStr(topWeapon);
    if (weapon == NULL)
        return NULL;

    char *backpack = itemToStr(topLoot);
    if (backpack == NULL) {
        free(weapon);
        return NULL;
    }

    char *str = saprintf("%s %d %s %s", pc->name, pc->coins, weapon, backpack);
    free(weapon);
    free(backpack);

    return str;
}

bool PC_equipItem(PC *pc, Item item) {
    if (item.type == TREASURE)
        return c11Stack_push(pc->backpack, &item);
    else
        return c11Queue_push(pc->weapons, &item) != NULL;
}

/**
 * @brief The comparison function used to sort the weapons of the player.
 * @param a A pointer to the first weapon.
 * @param b A pointer to the second weapon.
 * @return bool Wether a should come strictly before b.
 */
static bool compareWeapons(void *a, void *b) {
    Item *itemA = (Item *)a;
    Item *itemB = (Item *)b;
    if (itemA->durability != itemB->durability)
        return itemA->durability < itemB->durability;
    else
        return strcmp(itemA->name, itemB->name) < 0;
}

/**
 * @brief The comparison function used to sort the backpack of the player.
 * @param a A pointer to the first loot.
 * @param b A pointer to the second loot.
 * @return bool Wether a should come strictly before b.
 */
static bool compareLoots(void *a, void *b) {
    Item *itemA = (Item *)a;
    Item *itemB = (Item *)b;
    return itemB->value < itemA->value;
}

void PC_sortInventories(PC *pc) {
    c11Queue_sort(pc->weapons, compareWeapons);
    c11Stack_sort(pc->backpack, compareLoots);
}

static void *appendItem(void *ptr, void *acc) {
    char *itemStr = itemToStr(*(Item *)ptr);
    char *newStr = srprintf((char *)acc, " %s", itemStr);
    free(itemStr);
    return newStr;
}

char *PC_weaponsToStr(PC *pc) {
    char *str = malloc(5 * sizeof(char));
    strcpy(str, "****");
    C11QFailsafeReduceResult result =
        c11Queue_failsafeReduce(pc->weapons, appendItem, str);
    if (!result.success) {
        free(result.finalValue);
        return NULL;
    }
    return result.finalValue;
}

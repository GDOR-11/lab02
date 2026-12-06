// Arquivo: pc.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "pc.h"
#include "ces11_bst.h"
#include "ces11_cqueue.h"
#include "ces11_dlstack.h"
#include "item.h"
#include "npc.h"
#include "utils.h"
#include <stdio.h>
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
    pc->bestiary = c11Map_init(sizeof(char *), sizeof(size_t),
                               (int (*)(void *, void *))&strcmp);

    if (pc->weapons == NULL || pc->backpack == NULL || pc->bestiary == NULL) {
        if (pc->weapons != NULL)
            c11Queue_free(pc->weapons);
        if (pc->backpack != NULL)
            c11Stack_free(pc->backpack);
        if (pc->bestiary != NULL)
            c11Map_free(pc->bestiary);

        free(pc);
        return NULL;
    }

    return pc;
}

void PC_free(PC *pc) {
    c11Queue_free(pc->weapons);
    c11Stack_free(pc->backpack);
    c11Map_free(pc->bestiary);
    free(pc);
}

bool PC_equipItem(PC *pc, Item item) {
    if (item.type == TREASURE)
        return c11Stack_push(pc->backpack, &item);
    else
        return c11Queue_push(pc->weapons, &item) != NULL;
}

// inventory sorting (used on interaction with villagers) {{{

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

/**
 * @brief Sorts the items in the PC's inventories.
 * @param pc The playable character whose inventories will be sorted.
 */
static void sortInventories(PC *pc) {
    c11Queue_sort(pc->weapons, compareWeapons);
    c11Stack_sort(pc->backpack, compareLoots);
}

// }}}

// interactions with NPCs {{{

/**
 * @brief Game logic for interaction with monster.
 * @param pc The PC.
 * @param monster The monster.
 * @return The result of the interaction.
 */
static NpcInteractionResult interactWithMonster(PC *pc, Npc *monster) {
    int *prevVictories = c11Map_getOrSet(
        pc->bestiary, createCopy(monster->name, MAX_NPC_NAME_LEN),
        createBox(0, int));
    if (prevVictories == NULL)
        return (NpcInteractionResult){.success = false};

    monster->hp -= *prevVictories;
    if (monster->hp < 1)
        monster->hp = 1;

    while (monster->hp > 0 && !c11Queue_isEmpty(pc->weapons)) {
        Item *weapon = (Item *)c11Queue_front(pc->weapons);
        if (monster->hp >= weapon->durability) {
            monster->hp -= weapon->durability;
            c11Queue_pop(pc->weapons);
        } else {
            weapon->durability -= monster->hp;
            monster->hp = 0;
        }
    }

    bool survived = !(monster->hp > 0 && c11Queue_isEmpty(pc->weapons));

    if (survived) {
        if (!PC_equipItem(pc, monster->loot))
            return (NpcInteractionResult){.success = false};
        (*prevVictories)++;
    }

    return (NpcInteractionResult){true, survived};
}

/**
 * @brief Game logic for interaction with merchant.
 * @param pc The PC.
 * @param merchant The merchant.
 * @return The result of the interaction.
 */
static NpcInteractionResult interactWithMerchant(PC *pc, Npc *merchant) {
    for (int i = 0; i < 2 && !c11Stack_isEmpty(pc->backpack); i++) {
        Item item = *(Item *)c11Stack_top(pc->backpack);
        pc->coins += item.value * merchant->tradeRate;
        c11Stack_pop(pc->backpack);
    }
    return (NpcInteractionResult){true, true};
}

/**
 * @brief Game logic for interaction with villager.
 * @param pc The PC.
 * @param villager The villager.
 * @return The result of the interaction.
 */
static NpcInteractionResult
interactWithVillager(PC *pc, [[maybe_unused]] Npc *villager) {
    sortInventories(pc);
    return (NpcInteractionResult){true, true};
}

NpcInteractionResult PC_interactWithNPC(PC *pc, Npc *npc) {
    switch (npc->type) {
    case MONSTER:
        return interactWithMonster(pc, npc);
    case MERCHANT:
        return interactWithMerchant(pc, npc);
    case VILLAGER:
        return interactWithVillager(pc, npc);
    }
    fprintf(stderr, "You fucked around, now you found out.\n");
    exit(EXIT_FAILURE);
}

// }}}

// stringifications {{{

static void *appendItem(void *ptr, void *acc) {
    char *itemStr = itemToStr(*(Item *)ptr);
    char *newStr = srprintf(acc, " %s", itemStr);
    free(itemStr);
    if (newStr == NULL)
        free(acc);
    return newStr;
}

char *PC_weaponsToStr(PC *pc) {
    return c11Queue_reduce(pc->weapons, appendItem, createCopy("****", 5));
}

char *PC_backpackToStr(PC *pc) {
    return c11Stack_reduce(pc->backpack, appendItem, createCopy("****", 5));
}

static void *appendBestiaryEntry(void *name, void *victories, void *acc) {
    if (*(int *)victories == 0)
        return acc;

    char *newStr = srprintf(acc, " [%s, %d]", (char *)name, *(int *)victories);
    if (newStr == NULL)
        free(acc);
    return newStr;
}

char *PC_bestiaryToStr(PC *pc) {
    return c11Map_reduce(pc->bestiary, appendBestiaryEntry,
                         createCopy("****", 5));
}

// }}}

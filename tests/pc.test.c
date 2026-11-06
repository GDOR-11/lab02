#include "../pc.h"
#include "../ces11_cqueue.h"
#include "../ces11_dlstack.h"
#include "../utils.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

void testInventories(PC *pc, char *weapons, char *backpack) {
    char *pcWeapons = PC_weaponsToStr(pc);
    char *pcBackpack = PC_backpackToStr(pc);
    assert(strcmp(pcWeapons, weapons) == 0);
    assert(strcmp(pcBackpack, backpack) == 0);
    free(pcWeapons);
    free(pcBackpack);
}

// PC_interactWithNPC will be tested with gameplay, as its logic is quite
// complex and specific.
int main(void) {
    PC *pc = PC_init("THIS IS A VERY LONG NAME, DOES IT CAUSE AN OVERFLOW?");
    assert(pc->coins == 0);
    assert(c11Queue_isEmpty(pc->weapons));
    assert(c11Stack_isEmpty(pc->backpack));
    PC_free(pc);

    pc = PC_init("short name");
    assert(strcmp(pc->name, "short name") == 0);
    pc->coins = 9;

    testInventories(pc, "****", "****");

    {
        c11Map_set(pc->bestiary, createCopy("aab", 4), createBox(10, int));
        c11Map_set(pc->bestiary, createCopy("aaa", 4), createBox(5, int));
        c11Map_set(pc->bestiary, createCopy("aba", 4), createBox(15, int));
        c11Map_set(pc->bestiary, createCopy("baa", 4), createBox(20, int));
        char *bestiary = PC_bestiaryToStr(pc);
        assert(strcmp(bestiary,
                      "**** [aab, 10] [aaa, 5] [aba, 15] [baa, 20]") == 0);
        free(bestiary);
    }

    {
        PC_equipItem(pc, (Item){WEAPON, "Ah", -1, 37});
        PC_equipItem(pc, (Item){WEAPON, "aH", -2, 38});
        Item back = *(Item *)c11Queue_front(pc->weapons);
        assert(back.type == WEAPON);
        assert(strcmp(back.name, "Ah") == 0);
        assert(back.value == -1);
        assert(back.durability == 37);

        testInventories(pc, "**** [37, Ah] [38, aH]", "****");
    }

    {
        PC_equipItem(pc, (Item){TREASURE, "bH", 36, -1});
        PC_equipItem(pc, (Item){TREASURE, "Bh", 37, -1});
        Item top = *(Item *)c11Stack_top(pc->backpack);
        assert(top.type == TREASURE);
        assert(strcmp(top.name, "Bh") == 0);
        assert(top.value == 37);
        assert(top.durability == -1);

        testInventories(pc, "**** [37, Ah] [38, aH]", "**** [37, Bh] [36, bH]");
    }

    PC_free(pc);
}

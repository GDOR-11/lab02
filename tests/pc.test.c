#include "../pc.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    PC *pc = PC_init("THIS IS A VERY LONG NAME, DOES IT CAUSE AN OVERFLOW?");
    assert(pc->coins == 0);
    assert(c11Queue_isEmpty(pc->weapons));
    assert(c11Stack_isEmpty(pc->backpack));
    PC_free(pc);

    pc = PC_init("short name");
    assert(strcmp(pc->name, "short name") == 0);
    pc->coins = 9;

    char *str = PC_toStr(pc);
    assert(strcmp(str, "short name 9 {} {}") == 0);
    free(str);

    {
        PC_equipItem(pc, (Item){WEAPON, "Ah", -1, 37});
        PC_equipItem(pc, (Item){WEAPON, "aH", -2, 38});
        Item back = *(Item *)c11Queue_front(pc->weapons);
        assert(back.type == WEAPON);
        assert(strcmp(back.name, "Ah") == 0);
        assert(back.value == -1);
        assert(back.durability == 37);

        str = PC_toStr(pc);
        assert(strcmp(str, "short name 9 {WEAPON Ah -1 37} {}") == 0);
        free(str);
    }

    {
        PC_equipItem(pc, (Item){TREASURE, "Bh", 37, -1});
        Item top = *(Item *)c11Stack_top(pc->backpack);
        assert(top.type == TREASURE);
        assert(strcmp(top.name, "Bh") == 0);
        assert(top.value == 37);
        assert(top.durability == -1);

        str = PC_toStr(pc);
        assert(strcmp(str, "short name 9 {WEAPON Ah -1 37} "
                           "{TREASURE Bh 37 -1}") == 0);
        free(str);
    }

    PC_free(pc);
}

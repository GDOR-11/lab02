#include "../npc.h"
#include "../item.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    FILE *file = fopen("npcs.txt", "r");
    assert(file != NULL);

    {
        ReadNpcResult result = readNpc(file);
        assert(result.success);

        assert(result.npc.type == MONSTER);
        assert(strcmp(result.npc.name, "abcdefghijklmnopqrstuvwxyzABCDE") == 0);
        assert(result.npc.hp == 37);
        assert(result.npc.tradeRate == -1);
        assert(result.npc.loot.type == WEAPON);
        assert(strcmp(result.npc.loot.name, "a") == 0);
        assert(result.npc.loot.value == -1);
        assert(result.npc.loot.durability == 37);

        char *str = npcToStr(result.npc);
        assert(strcmp(str, "MONSTER abcdefghijklmnopqrstuvwxyzABCDE 37 -1 "
                           "{WEAPON a -1 37}") == 0);
        free(str);
    }

    {
        ReadNpcResult result = readNpc(file);
        assert(result.success);

        assert(result.npc.type == VILLAGER);
        assert(strcmp(result.npc.name, "chagas") == 0);
        assert(result.npc.hp == -1);
        assert(result.npc.tradeRate == -1);
        assert(result.npc.loot.durability == 37);

        char *str = npcToStr(result.npc);
        assert(strcmp(str, "VILLAGER chagas -1 -1 {WEAPON a -1 37}") == 0);
        free(str);
    }

    {
        ReadNpcResult result = readNpc(file);
        assert(result.success);

        assert(result.npc.type == MERCHANT);
        assert(strcmp(result.npc.name, "chaga") == 0);
        assert(result.npc.hp == -1);
        assert(result.npc.tradeRate - 37.3 < 1e-6);
        assert(result.npc.loot.durability == 37);

        char *str = npcToStr(result.npc);
        assert(strcmp(str, "MERCHANT chaga -1 37.3 {WEAPON a -1 37}") == 0);
        free(str);
    }

    {
        ReadNpcResult result = readNpc(file);
        assert(!result.success);

        char trash;
        fscanf(file, " %c%c", &trash, &trash);
        result = readNpc(file);
        assert(result.success);

        assert(result.npc.type == VILLAGER);
        assert(strcmp(result.npc.name, "VILLAGER") == 0);
        assert(result.npc.hp == -1);
        assert(result.npc.tradeRate == -1);
        assert(result.npc.loot.durability == 37);

        char *str = npcToStr(result.npc);
        assert(strcmp(str, "VILLAGER VILLAGER -1 -1 {WEAPON a -1 37}") == 0);
        free(str);
    }

    for (int i = 0; i < 5; i++) {
        ReadNpcResult result = readNpc(file);
        assert(!result.success);
        while (fgetc(file) != '\n')
            ;
    }

    fclose(file);
}

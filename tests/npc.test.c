#include "../npc.h"
#include "../item.h"
#include "../utils.h"
#include <assert.h>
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
    }

    {
        ReadNpcResult result = readNpc(file);
        assert(result.success);

        assert(result.npc.type == VILLAGER);
        assert(strcmp(result.npc.name, "chagas") == 0);
        assert(result.npc.hp == -1);
        assert(result.npc.tradeRate == -1);
    }

    {
        ReadNpcResult result = readNpc(file);
        assert(result.success);

        assert(result.npc.type == MERCHANT);
        assert(strcmp(result.npc.name, "chaga") == 0);
        assert(result.npc.hp == -1);
        assert(result.npc.tradeRate == -1);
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
    }

    for (int i = 0; i < 5; i++) {
        ReadNpcResult result = readNpc(file);
        assert(!result.success);
        while (fgetc(file) != '\n')
            ;
    }

    fclose(file);
}

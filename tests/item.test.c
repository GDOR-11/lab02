#include "../item.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *file = fopen("items.txt", "r");
    assert(file != NULL);

    {
        ReadItemResult result = readItem(file);
        assert(result.success);

        assert(result.item.type == WEAPON);
        assert(strcmp(result.item.name, "abcdefghijklmnopqrstuvwxyzABCDE") ==
               0);
        assert(result.item.value == -1);
        assert(result.item.durability == 37);

        assert(strcmp(itemToStr(result.item),
                      "{WEAPON abcdefghijklmnopqrstuvwxyzABCDE -1 37}") == 0);
    }

    {
        ReadItemResult result = readItem(file);
        assert(result.success);

        assert(result.item.type == TREASURE);
        assert(strcmp(result.item.name, "1") == 0);
        assert(result.item.value == 37);
        assert(result.item.durability == -1);

        assert(strcmp(itemToStr(result.item), "{TREASURE 1 37 -1}") == 0);
    }

    {
        ReadItemResult result = readItem(file);
        assert(result.success);

        assert(result.item.type == WEAPON);
        assert(strcmp(result.item.name, "") == 0);
        assert(result.item.value == 0);
        assert(result.item.durability == 0);

        assert(strcmp(itemToStr(result.item), "{}") == 0);
    }

    {
        ReadItemResult result = readItem(file);
        assert(!result.success);

        int trash;
        fscanf(file, "%d", &trash);
        assert(trash == 8);

        result = readItem(file);
        assert(result.success);

        assert(result.item.type == TREASURE);
        assert(strcmp(result.item.name, "abc") == 0);
        assert(result.item.value == 37);
        assert(result.item.durability == -1);

        assert(strcmp(itemToStr(result.item), "{TREASURE abc 37 -1}") == 0);
    }

    for (int i = 0; i < 3; i++) {
        ReadItemResult result = readItem(file);
        assert(!result.success);
        while (fgetc(file) != '\n')
            ;
    }

    fclose(file);
}

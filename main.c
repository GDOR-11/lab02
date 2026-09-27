// Arquivo: main.c
//
// [CES-11] T30.4: Lab02
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

// TODO: document and test everything
// TODO: actually do the TODO
// TODO: stop ignoring myself

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ces11_cqueue.h"
#include "ces11_dlstack.h"
#include "item.h"
#include "npc.h"
#include "pc.h"

#define ASCII_FILENAME "ascii.txt"

/**
 * @brief Executes all the actions involved in attacking a monster (a.k.a.
 *        everything that happens between the encounter and the death of either
 *        the pc of the monster)
 * @param pc The player.
 * @param monster The monster.
 * @return Whether the player lived after the encounter.
 */
// TODO: semitested
bool attackMonster(PC *pc, Npc *monster);

/**
 * @brief Executes all actions involved in selling loot to a merchant (a.k.a.
 *        everything that happens from the encounter to when the player can't
 *        sell the top item in the backpack)
 * @param pc The player.
 * @param merchant The merchant.
 */
// TODO: semitested
void sellToMerchant(PC *pc, Npc *merchant);

// TODO: semitested
int main(int argc, char *argv[]) {
    // note for the entire main function:
    // fprintfs into stderr are intentionally not checked for errors because, at
    // that point, there is honestly not a lot else to do.
    //
    // you'll notice that the pattern here tends to be trying to do something
    // and, on failure, panicking (fprintf-ing into stderr, setting exit_status
    // to EXIT_FAILURE and cleaning up). This is because the majority of
    // errors aren't recoverable in this situation, so there really isn't
    // anything else to do.

    // goto cleanup_and_exit; deconstructs there variables (if non-NULL) and
    // exits with exit_status.
    FILE *input = NULL, *output = NULL, *ascii = NULL;
    PC *pc = NULL;
    int exit_status = EXIT_SUCCESS;

    if (argc != 3) {
        fprintf(stderr, "This program expects exactly 2 arguments.\n");
        exit_status = EXIT_FAILURE;
        goto cleanup_and_exit;
    }

    char *input_filename = argv[1];
    char *output_filename = argv[2];

    input = fopen(input_filename, "r");
    output = fopen(output_filename, "w");
    ascii = fopen(ASCII_FILENAME, "r");

    // if one of the files couldn't be opened, print a relevant error message to
    // stderr and exit.
    if (input == NULL || output == NULL || ascii == NULL) {
        char *filename;
        if (input == NULL)
            filename = input_filename;
        else if (output == NULL)
            filename = output_filename;
        else
            filename = ASCII_FILENAME;

        fprintf(stderr, "Could not open file \"%s\". (%s)\n", filename,
                strerror(errno));
        exit_status = EXIT_FAILURE;
        goto cleanup_and_exit;
    }

    // copy the contents of ascii into output.
    while (!feof(ascii)) {
        char line[256];
        // if fgets fails and it's not because of EOF, panic.
        if (fgets(line, 256, ascii) == NULL && !feof(ascii)) {
            fprintf(stderr, "Error while reading the file \"%s\". (%s)\n",
                    ASCII_FILENAME, strerror(errno));
            exit_status = EXIT_FAILURE;
            goto cleanup_and_exit;
        }
        // if fputs fails, panic.
        if (fputs(line, output) == EOF) {
            fprintf(stderr, "Error while writing to the file \"%s\". (%s)\n",
                    output_filename, strerror(errno));
            exit_status = EXIT_FAILURE;
            goto cleanup_and_exit;
        }
    }

    pc = PC_init("tanto faz");
    // if creating the player or equiping the starting item fails, panic.
    if (pc == NULL ||
        !PC_equipItem(pc, (Item){WEAPON, "StickOfTruth", -1, 2})) {
        fprintf(stderr, "Out of memory.\n");
        exit_status = EXIT_FAILURE;
        goto cleanup_and_exit;
    }

    while (!feof(input)) {
        // attempt to read and NPC and, on failure, panic.
        ReadNpcResult npcResult = readNpc(input);
        if (!npcResult.success) {
            fprintf(stderr,
                    "Parsing error while reading NPC data from \"%s\".\n",
                    argv[1]);
            exit_status = EXIT_FAILURE;
            goto cleanup_and_exit;
        }
        // important for reaching EOF and exiting the loop.
        fscanf(input, " ");

        Npc npc = npcResult.npc;

        // this is the core of the game logic
        switch (npc.type) {
        case MONSTER:
            // attempt to attack the monster.
            if (!attackMonster(pc, &npc)) {
                // if there was an error while writing game over to output,
                // panic
                if (fprintf(output, "#### |Game Over| ####\n") < 0) {
                    fprintf(stderr,
                            "Error while writing to the file \"%s\". (%s)\n",
                            output_filename, strerror(errno));
                    exit_status = EXIT_FAILURE;
                }
                // whether or not there was a panic, we want to end the game.
                goto cleanup_and_exit;
            }
            // attempt to equip an item and, on failure, panic.
            if (!PC_equipItem(pc, npc.loot)) {
                fprintf(stderr, "Out of memory.\n");
                exit_status = EXIT_FAILURE;
                goto cleanup_and_exit;
            }
            break;
        case MERCHANT:
            sellToMerchant(pc, &npc);
            break;
        case VILLAGER:
            break;
        }
    }

    // attempt to write a game over message and, on failure, panic.
    if (fprintf(output, "#### |The End| Score: %d ####", pc->coins) < 0) {
        fprintf(stderr, "Error while writing to the file \"%s\". (%s)\n",
                output_filename, strerror(errno));
        exit_status = EXIT_FAILURE;
        goto cleanup_and_exit;
    }

cleanup_and_exit:
    if (input != NULL)
        fclose(input);
    if (output != NULL)
        fclose(output);
    if (ascii != NULL)
        fclose(ascii);
    if (pc != NULL)
        PC_free(pc);

    return exit_status;
}

bool attackMonster(PC *pc, Npc *monster) {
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
    return !(monster->hp > 0 && c11Queue_isEmpty(pc->weapons));
}

void sellToMerchant(PC *pc, Npc *merchant) {
    while (!c11Stack_isEmpty(pc->backpack)) {
        Item item = *(Item *)c11Stack_top(pc->backpack);
        pc->coins += item.value * merchant->tradeRate;
        c11Stack_pop(pc->backpack);
    }
}

#include <string.h>
#include <stdio.h>
#include "game.h"

/*
 * @0002caf0: read the save information of the ten save slots. Slot n
 * (1 to 10) is the file game_n/saveinfo.dat; its record is cleared first
 * and then read from the file, if the file exists.
 */
void load_save_infos(void)
{
    short slot;
    char path[24];
    FILE *f;

    for (slot = 0; slot < 10; slot++) {
        strcpy(path, "game_");
        strcat(path, format_decimal(slot + 1));
        strcat(path, "/saveinfo.dat");
        save_slots[slot].in_use = 0;
        f = fopen(path, "rb");
        if (f != NULL) {
            fread(&save_slots[slot], 1, sizeof(struct save_info), f);
            fclose(f);
        }
    }
}

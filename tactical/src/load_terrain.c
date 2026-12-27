#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

#define RECORD_LIMIT 0x100 /* more terrain records than this is an error */

/*
 * @00032cb0: load one terrain: its picture offsets (.tab), its pictures
 * (.pck) and its terrain records (.mcd). The files are looked for in
 * "terrain/" under the name given. The two tables go into the next entry of
 * terrain_sets; the records go behind those in mcd_records, get the addresses
 * of both tables, and their record numbers die_mcd and alt_mcd are moved up
 * to match. A failed load prints a message and waits for a key. After the
 * pictures are read the table is tested a second time (inferred from the
 * bytes: a slip of the original, which never notices missing pictures).
 */
void load_terrain(char *name)
{
    char pck_path[38] = "terrain/";
    char tab_path[38] = "terrain/";
    char mcd_path[38] = "terrain/";
    struct terrain_set *set = &terrain_sets[terrain_count];
    struct mcd_rec *rec;
    short i;
    short n;

    strcpy(data_dir, dir_arg);
    strcat(pck_path, name);
    strcat(pck_path, ".pck");
    strcat(tab_path, name);
    strcat(tab_path, ".tab");
    strcat(mcd_path, name);
    strcat(mcd_path, ".mcd");
    set->offsets = read_file_in_full(tab_path);
    if (set->offsets != NULL) {
        set->picture_count = last_file_size / 2;
        picture_words_total += last_file_size / 2;
        set->pictures = read_file_in_full(pck_path);
        if (set->offsets != NULL) {
            strcpy(set->name, name);
            picture_data_ptr += last_file_size;
            terrain_count++;
            if (load_data_file(&mcd_records[next_mcd_index], mcd_path) != 0) {
                n = last_file_size / sizeof(struct mcd_rec);
                for (i = next_mcd_index; i < next_mcd_index + n; i++) {
                    rec = &mcd_records[i];
                    rec->pictures = terrain_sets[terrain_count - 1].pictures;
                    rec->picture_offsets =
                        terrain_sets[terrain_count - 1].offsets;
                    if (rec->die_mcd != 0) {
                        rec->die_mcd += next_mcd_index;
                    }
                    rec->alt_mcd += next_mcd_index;
                }
                next_mcd_index += n;
                if (next_mcd_index > RECORD_LIMIT) {
                    printf("Too many mapcodes loaded! terminate!");
                    getch();
                    exit(0);
                }
            } else {
                printf("\nNot enough room for mapcodes!");
                getch();
            }
        } else {
            printf("\nNot enough room for graphics data!");
            getch();
        }
    } else {
        printf("\nNot enough room for graphics table!");
        getch();
    }
}

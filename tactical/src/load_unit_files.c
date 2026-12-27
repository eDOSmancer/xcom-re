#include <string.h>
#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

#define UNIT_SLOTS 80
#define KIND_COUNT 20
#define KIND_NONE -1

/*
 * @0002db50: load the files of a battle: the terrain files (blanks and the
 * lists of the chosen terrain and craft), then give every unit entry its
 * unit record, and read the pck/tab sprite files of each unit kind in use
 * (with a Chryssalid also those of the Zombie). The units get their sprite
 * pointers.
 */
void load_unit_files(void)
{
    short k;
    struct battle_unit *group;
    short j;
    char path[48];
    char prefix[7] = "units/";
    struct terrain_files *terrain;
    short n;
    short i;
    struct battle_unit *unit;

    unit = battle_units;
    strcpy(data_dir, dir_arg);
    n = geodata_block[0].pass;
    terrain = &terrain_file_table[n];
    next_mcd_index = 0;
    load_terrain("blanks");
    for (i = 0; i < terrain->count; i++) {
        load_terrain(terrain->files[i]);
    }
    if (mission_state.mission_mode < 2 || mission_state.mission_mode == 4) {
        i = geodata_block[0].craft_id;
        for (j = 0; j < unit_file_lists[i].count; j++) {
            load_terrain(unit_file_lists[i].names[j]);
        }
        if (mission_state.mission_mode == 0) {
            k = geodata_block[0].ufo_id;
            for (j = 0; j < unit_file_lists[k].count; j++) {
                load_terrain(unit_file_lists[k].names[j]);
            }
        }
    }
    k = 0;
    i = 0;
    do {
        if (entries[i].in_group) {
            group = &battle_units[k];
            entries[i].source = group;
            i++;
            entries[i].source = group;
            i++;
            entries[i].source = group;
            i++;
            entries[i].source = group;
        } else {
            entries[i].source = &battle_units[k];
        }
        i++;
        k++;
    } while (i < UNIT_SLOTS);
    for (i = 0; i < KIND_COUNT; i++) {
        unit_sprite_sets[i].pck = NULL;
    }
    for (i = 0; i < UNIT_SLOTS; i++, unit++) {
        if (entries[i].is_active
                && (!entries[i].in_group || entries[i].part == 0)) {
            unit = entries[i].source;
            if (unit->unit_kind != KIND_NONE
                    && unit_sprite_sets[unit->unit_kind].pck == NULL) {
                strcpy(path, prefix);
                strcat(path, unit_kind_names[unit->unit_kind]);
                strcat(path, ".pck");
                unit_sprite_sets[unit->unit_kind].pck
                        = read_file_in_full(path);
                strcpy(path, prefix);
                strcat(path, unit_kind_names[unit->unit_kind]);
                strcat(path, ".tab");
                unit_sprite_sets[unit->unit_kind].tab
                        = read_file_in_full(path);
                if (unit->unit_kind == KIND_CHRYSSALID && zombie_pck == 0) {
                    zombie_pck = (int)read_file_in_full("units/zombie.pck");
                    unit_tab_file = read_file_in_full("units/zombie.tab");
                }
            }
        }
    }
    for (n = 0, unit = battle_units; n < UNIT_SLOTS; n++, unit++) {
        if (unit->unit_kind != KIND_NONE) {
            unit->sprite_base = (int)unit_sprite_sets[unit->unit_kind].pck;
            unit->sprite_table = unit_sprite_sets[unit->unit_kind].tab;
        }
    }
}

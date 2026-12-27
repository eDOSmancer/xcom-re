#include <conio.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

#define BLOCK 10             /* cells along each side of a map block */
#define NO_BLOCK 100         /* from here on a cell value is no block */
#define UNIT_SLOTS 80
#define MARK_SLOTS 400
#define SMOKE_BYTES 1250
#define KIND_COUNT 20
#define KIND_NONE -1
#define SEEN_ALL 7
#define BASE_SIDE 6          /* blocks along each side of a base */
#define TYPE_EXPLODES 2

/*
 * @00031be0: build the battle map of a new mission. The map size, the
 * terrain and the blocks come from missdat/geodata.dat, the rest of the
 * mission from missdat/mission.dat.
 * The craft of the player (craft_id) is on the map in the modes 0, 1 and 4,
 * a UFO (ufo_id) only in mode 0. ufo and ufo_shift are not set in mode 1:
 * there the geoscape places one object, and placed[0] is never a UFO.
 */
void load_battle_map(void)
{
    short i;
    unsigned char *q;
    struct terrain_files *terrain;
    struct battle_unit *source;
    short ufo;
    short size;
    short offset;
    char number[3] = "00";
    short row;
    char name[16];
    short x;
    struct battle_unit *unit = battle_units;
    short range;
    short col;
    char path[48];
    short level;
    char prefix[7] = "units/";
    short j;
    short next;
    short last_row;
    short last_col;
    short y;
    short last_level;
    short k;
    short first_col;
    short craft_shift;
    short first_row;
    unsigned short n;
    short ufo_shift;
    short craft;
    short shift_used;
    short value;
    unsigned char *p;
    short pass;

    data_dir[0] = 0;
    load_data_file(geodata_block, "missdat/geodata.dat");
    pass = geodata_block[0].pass;
    terrain = &terrain_file_table[pass];
    grid_height = geodata_block[0].width * BLOCK;
    grid_width = geodata_block[0].height * BLOCK;
    grid_levels = geodata_block[0].levels;
    level_cells = grid_height * grid_width;
    floor_level = grid_levels - 1;
    load_data_file(&mission_state, "missdat/mission.dat");
    map = _nmalloc(level_cells * grid_levels * 4);
    if (map == NULL) {
        printf("couldnt allocate memory for map");
        getch();
        exit(1);
    }
    source_map = _nmalloc(level_cells * grid_levels + 4);
    if (source_map == NULL) {
        printf("couldnt allocate memory for source_map");
        getch();
        exit(1);
    }
    source_map_2 = _nmalloc(level_cells * grid_levels + 4);
    if (source_map_2 == NULL) {
        printf("couldnt allocate memory for source_map");
        getch();
        exit(1);
    }
    seemap = _nmalloc(level_cells * grid_levels);
    if (seemap == NULL) {
        printf("couldnt allocate memory for seemap");
        getch();
        exit(1);
    }
    p = (unsigned char *)map;
    for (n = 0; n < level_cells * grid_levels * 4; n++) {
        *p++ = 0;
    }
    for (n = 0; n < MARK_SLOTS; n++) {
        cell_marks[n].blast_kind = 0;
    }
    for (n = 0; n < SMOKE_BYTES; n++) {
        smoke_bitmap[n] = 0;
    }

    next_mcd_index = 0;
    load_terrain("blanks");
    for (i = 0; i < terrain->count; i++) {
        load_terrain(terrain->files[i]);
    }
    craft_shift = next_mcd_index - 2;
    if (mission_state.mission_mode < 2 || mission_state.mission_mode == 4) {
        craft = geodata_block[0].craft_id;
        for (i = 0; i < unit_file_lists[craft].count; i++) {
            load_terrain(unit_file_lists[craft].names[i]);
        }
        if (mission_state.mission_mode == 0
                || mission_state.mission_mode >= 4) {
            ufo_shift = next_mcd_index - 2;
            ufo = geodata_block[0].ufo_id;
            for (i = 0; i < unit_file_lists[ufo].count; i++) {
                load_terrain(unit_file_lists[ufo].names[i]);
            }
        }
    }

    for (i = 0; i < geodata_block[0].width; i++) {
        for (j = 0; j < geodata_block[0].height; j++) {
            value = geodata_block[0].cell[j + i * geodata_block[0].height];
            if (value < NO_BLOCK) {
                number[0] = value / 10 + '0';
                number[1] = value % 10 + '0';
                strcpy(name, terrain_file_table[pass].name);
                strcat(name, number);
                load_map_block(name, i * BLOCK, j * BLOCK,
                        geodata_block[0].levels, 0,
                        geodata_block[0].flags[i * geodata_block[0].height
                                + j]);
            }
        }
    }

    /* inferred: the passages between the modules of a base */
    if (mission_state.mission_mode == 2) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                value = geodata_block[0].cell[i * BASE_SIDE + j];
                if (value < 20 && value != 16 && value != 17
                        && geodata_block[0].cell[(i + 1) * BASE_SIDE + j]
                            < 20) {
                    offset = i * 600 + j * BLOCK + 543;
                    p = (unsigned char *)&map[level_cells + offset];
                    *p++ = 9;
                    *p++ = 15;
                    *p++ = 0;
                    *p++ = 0;
                    *p++ = 9;
                    p++;
                    *p++ = 0;
                    *p++ = 0;
                    *p++ = 9;
                    p++;
                    *p++ = 0;
                    *p++ = 0;
                    p++;
                    *p = 15;
                    p += 229;
                    *p = 0;
                    p += 4;
                    *p = 0;
                    p += 4;
                    *p = 0;
                }
                if (value < 20 && value != 16 && value != 18
                        && geodata_block[0].cell[i * BASE_SIDE + j + 1]
                            < 20) {
                    offset = i * 600 + j * BLOCK + 189;
                    p = (unsigned char *)&map[level_cells + offset];
                    *p++ = 9;
                    *p++ = 0;
                    *p++ = 16;
                    *p++ = 0;
                    p++;
                    *p = 0;
                    p += 235;
                    *p++ = 9;
                    *p++ = 0;
                    p++;
                    *p++ = 0;
                    p++;
                    *p = 0;
                    p += 235;
                    *p++ = 9;
                    *p++ = 0;
                    p++;
                    *p++ = 0;
                    p++;
                    *p = 0;
                    p += 237;
                    *p = 16;
                }
            }
        }
    }

    /* inferred: the same for the alien bases */
    if (mission_state.mission_mode == 3 || mission_state.mission_mode == 5) {
        size = geodata_block[0].width;
        for (i = 0; i < size; i++) {
            for (j = 0; j < size; j++) {
                value = geodata_block[0].cell[j + (i + 1) * size];
                if (i < size - 1 && value != 0xfe && value != 0xfd) {
                    offset = i * size * 100 + j * BLOCK + size * 90 + 3;
                    p = (unsigned char *)&map[level_cells + offset];
                    *p++ = 65;
                    *p++ = 87;
                    *p++ = 0;
                    *p++ = 0;
                    *p++ = 65;
                    p++;
                    *p++ = 0;
                    *p++ = 0;
                    *p++ = 65;
                    p++;
                    *p++ = 0;
                    *p++ = 0;
                    p++;
                    *p = 87;
                    p += size * 40 - 11;
                    p--;
                    if (*p == 0) {
                        *p = 88;
                    }
                    p++;
                    *p = 0;
                    p += 4;
                    *p = 0;
                    p += 4;
                    *p = 0;
                }
                next = geodata_block[0].cell[i * size + j + 1];
                if (j < size - 1 && next != 0xff && next != 0xfd) {
                    offset = i * size * 100 + j * BLOCK + size * 30 + 9;
                    p = (unsigned char *)&map[level_cells + offset];
                    *p++ = 65;
                    *p++ = 0;
                    *p++ = 86;
                    *p++ = 0;
                    p++;
                    *p = 88;
                    p += size * 40 - 5;
                    *p++ = 65;
                    *p++ = 0;
                    p++;
                    *p++ = 0;
                    p++;
                    *p = 0;
                    p += size * 40 - 5;
                    *p++ = 65;
                    *p++ = 0;
                    p++;
                    *p++ = 0;
                    p++;
                    *p = 0;
                    p += size * 40 - 5;
                    p += 2;
                    *p = 86;
                }
            }
        }
    }

    /* the crafts: is_ufo is 1 for the UFOs, 0 for those of the player;
       names[5] of a list is the name of the map block */
    if (mission_state.mission_mode < 2 || mission_state.mission_mode == 4) {
        for (i = 0; i < geodata_block[0].placed_count; i++) {
            if (unit_file_lists[geodata_block[0].placed[i].id].is_ufo
                    == 0) {
                shift_used = craft_shift;
                k = craft;
            } else {
                shift_used = ufo_shift;
                k = ufo;
            }
            strcpy(name, unit_file_lists[k].names[5]);
            load_map_block(name, geodata_block[0].placed[i].x10,
                    geodata_block[0].placed[i].y10,
                    geodata_block[0].levels, shift_used, 1);
        }
    }
    flag_special_cells();

    for (i = 0; i < UNIT_SLOTS; i++) {
        entries[i].is_active = 0;
        battle_units[i].unit_kind = KIND_NONE;
        battle_units[i].unk_26[2] = 0xff;
    }
    data_dir[0] = 0;
    load_data_file(key_slots, "missdat/obposref.dat");
    load_data_file(entries, "missdat/unipos.dat");
    load_data_file(battle_units, "missdat/uniref.dat");
    for (i = 0; i < UNIT_SLOTS; i++) {
        battle_units[i].anim_frame = 0;
    }
    for (k = 0, i = 0; i < UNIT_SLOTS; k++, i++) {
        if (entries[i].in_group) {
            source = &battle_units[k];
            entries[i].source = source;
            i++;
            entries[i].source = source;
            i++;
            entries[i].source = source;
            i++;
            entries[i].source = source;
        } else {
            entries[i].source = &battle_units[k];
        }
    }
    for (i = 0; i < KIND_COUNT; i++) {
        unit_sprite_sets[i].pck = NULL;
    }

    strcpy(data_dir, dir_arg);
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
                /* its victims become zombies */
                if (unit->unit_kind == KIND_CHRYSSALID) {
                    zombie_pck = (int)read_file_in_full("units/zombie.pck");
                    unit_tab_file = read_file_in_full("units/zombie.tab");
                }
            }
        }
    }
    for (i = 0, unit = battle_units; i < UNIT_SLOTS; i++, unit++) {
        if (unit->unit_kind != KIND_NONE) {
            unit->sprite_base = (int)unit_sprite_sets[unit->unit_kind].pck;
            unit->sprite_table = unit_sprite_sets[unit->unit_kind].tab;
        }
    }
    place_entries_on_spawn_points();

    /* inferred: a crash, most of the power sources have blown up */
    if (mission_state.field_4f != 0) {
        q = (unsigned char *)map;
        for (level = 0; level < grid_levels; level++) {
            for (row = 0; row < grid_height; row++) {
                for (col = 0; col < grid_width; col++) {
                    for (n = 0; n < 4; n++, q++) {
                        if (*q != 0) {
                            value = *q;
                            if (mcd_records[value].target_type
                                        == TYPE_EXPLODES
                                    && random_upto(100) < 75) {
                                range = random_upto(70) + 180;
                                sounds_off = 1;
                                play_effect(col, row, level, range, 2, 10, 0);
                                sounds_off = 0;
                            }
                        }
                    }
                }
            }
        }
    }

    p = source_map;
    for (n = 0; n < level_cells * grid_levels; n++) {
        *p++ = 16;
    }
    switch (mission_state.mission_mode) {
    case 0:
    case 1:
        if (mission_state.daylight > 24) {
            mission_state.daylight = 24;
        }
        light_open = mission_light_levels[mission_state.daylight];
        light_roofed = light_open + 4;
        break;
    case 2:
        light_open = 8;
        light_roofed = 8;
        break;
    case 3:
    case 4:
    case 5:
        light_open = 16;
        light_roofed = 16;
        break;
    }
    if (DAT_00071c4c != 0) {
        light_open = 0;
        light_roofed = 0;
    }

    /* what is seen at the start: the place of the player's craft, or all */
    p = seemap;
    for (n = 0; n < level_cells * grid_levels; n++) {
        *p = 0;
        if (DAT_00071c4c != 0) {
            *p = 0xff;
        }
        p++;
    }
    last_level = grid_levels;
    level = last_level - unit_file_lists[geodata_block[0].craft_id].levels;
    y = geodata_block[0].placed[0].y10;
    first_col = y;
    x = geodata_block[0].placed[0].x10;
    first_row = x;
    last_col = y + unit_file_lists[geodata_block[0].craft_id].columns * BLOCK;
    last_row = x + unit_file_lists[geodata_block[0].craft_id].rows * BLOCK;
    if (mission_state.mission_mode == 2) {
        for (i = 0; i < level_cells * grid_levels; i++) {
            seemap[i] = SEEN_ALL;
        }
    }
    if (mission_state.mission_mode < 2 || mission_state.mission_mode == 4) {
        for (; level < last_level; level++) {
            for (row = first_row; row < last_row; row++) {
                for (col = first_col; col < last_col; col++) {
                    (seemap + level * level_cells + row * grid_width)[col]
                            = SEEN_ALL;
                }
            }
        }
    }
    if (mission_state.mission_mode != 5) {
        hand_out_item_slots();
    }
}

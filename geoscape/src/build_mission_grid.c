#include <conio.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include "game.h"

#define CELL_EMPTY 0xfc      /* cell not yet set */
#define CELL_RIGHT 0xff      /* the other three cells of a 2 x 2 block */
#define CELL_BELOW 0xfe
#define CELL_LAST 0xfd
#define CELL_START 15         /* first cell of the block placed first */
#define CELL_SINGLE 4        /* put on two cells */
#define CELL_COMMON 7        /* 39 of 100 of the cells that are left */
#define SCREEN_COLOUR 0x86
#define UNIPOS_RECORDS 80
#define UNIREF_RECORDS 80
#define OBPOS_RECORDS 170

/*
 * @00036230: builds the 6 x 6 map of a mission in geodata_block[0]: one
 * block of 2 x 2 cells first, two single cells, up to four more blocks (ten
 * tries each) and random single cells in the rest. Then it loads the three
 * position files of the mission, drops the objects that belong to side 1 or
 * to nobody, counts the units of the other side (unipos_count) and their
 * records (uniref_count), saves the files again and shows the text of the
 * mission until a click.
 */
void build_mission_grid(void)
{
    short i;
    int key;
    struct entry14 *entry;
    short p;
    struct key_slot *slot;
    short pass;
    short colour;
    short cells;
    short k;
    short other = 0;
    short width;

    width = 6;
    play_sound(0x88, 0x3f, 0xa0);
    geodata_block[0].width = width;
    geodata_block[0].height = width;
    geodata_block[0].levels = 2;
    geodata_block[0].placed_count = 0;
    geodata_block[0].pass = 4;
    mission_state.mission_mode = 5;
    cells = width * width;
    for (i = 0; i < cells; i++) {
        geodata_block[0].cell[i] = CELL_EMPTY;
        geodata_block[0].flags[i] = 1;
    }
    p = random_upto(width - 2) * width + random_upto(width - 2);
    geodata_block[0].cell[p] = CELL_START;
    geodata_block[0].cell[p + 1] = CELL_RIGHT;
    geodata_block[0].cell[p + width] = CELL_BELOW;
    geodata_block[0].cell[p + width + 1] = CELL_LAST;
    k = 0;
    while (k != 2) {
        p = random_upto(cells - 1);
        if (geodata_block[0].cell[p] == CELL_EMPTY) {
            k++;
            geodata_block[0].cell[p] = CELL_SINGLE;
        }
    }
    for (k = 0; k < width - 2; k++) {
        for (i = 0; i < 10; i++) {
            p = random_upto(width - 2) * width + random_upto(width - 2);
            if (geodata_block[0].cell[p] == CELL_EMPTY
                && geodata_block[0].cell[p + 1] == CELL_EMPTY
                && geodata_block[0].cell[p + width] == CELL_EMPTY
                && geodata_block[0].cell[p + width + 1] == CELL_EMPTY) {
                geodata_block[0].cell[p] = random_upto(2) + 1;
                geodata_block[0].cell[p + 1] = CELL_RIGHT;
                geodata_block[0].cell[p + width] = CELL_BELOW;
                geodata_block[0].cell[p + width + 1] = CELL_LAST;
                break;
            }
        }
    }
    i = 0;
    if (cells > 0) {
        do {
            if (geodata_block[0].cell[i] == CELL_EMPTY) {
                if ((short)random_upto(100) > 60) {
                    geodata_block[0].cell[i] = CELL_COMMON;
                } else {
                    geodata_block[0].cell[i] = random_upto(9) + 5;
                }
            }
            i++;
        } while (i < cells);
    }
    unipos_recs = _nmalloc(UNIPOS_RECORDS * 14);
    obposref_recs = _nmalloc(OBPOS_RECORDS * 16);
    uniref_recs = _nmalloc(UNIREF_RECORDS * 124);
    if (unipos_recs == NULL || obposref_recs == NULL || uniref_recs == NULL) {
        printf(msg_no_mem_mission_grid);
        getch();
        exit(0);
    }
    load_data_file(unipos_recs, unitpos_file_name);
    load_data_file(uniref_recs, uniref2_file_name);
    load_data_file(obposref_recs, obpos2_file_name);
    for (i = 0, slot = obposref_recs; i < OBPOS_RECORDS; i++, slot++) {
        if (slot->kind != -1) {
            if (slot->key != -1) {
                other = obposref_recs[slot->key].entry_index;
                if (other == -1 || unipos_recs[other].side == 1) {
                    slot->kind = -1;
                }
            } else {
                if (slot->entry_index == -1) {
                    slot->kind = -1;
                } else if (unipos_recs[slot->entry_index].side == 1) {
                    slot->kind = -1;
                }
            }
        }
    }
    unipos_count = 0;
    uniref_count = 0;
    for (k = 0, entry = unipos_recs; k < UNIPOS_RECORDS; k++, entry++) {
        if (entry->side == 1 && entry->bit_6 == 0) {
            break;
        }
        entry->turns_counted = 0xff;
        uniref_recs[uniref_count].height = 0;
        unipos_count++;
        if (entry->in_group == 0 || entry->part == 0) {
            uniref_count++;
        }
    }
    for (k = 0, entry = unipos_recs; k < UNIPOS_RECORDS; k++, entry++) {
        if (entry->is_active != 0) {
            if (entry->side == 1) {
                entry->is_active = 0;
                if (entry->in_group != 0) {
                    unipos_recs[k + 1].is_active = 0;
                    unipos_recs[k + 2].is_active = 0;
                    unipos_recs[k + 3].is_active = 0;
                }
            }
            if (entry->side == 0) {
                entry->y = -1;
            }
        }
    }
    build_units_of_kind(15, 5);
    mission_state.field_4a = 0;
    mission_state.mission_outcome = 0;
    mission_state.is_crash_site = 0;
    init_tables();
    save_geoscape_files();
    pending_action = 3;
    _nfree(uniref_recs);
    _nfree(unipos_recs);
    _nfree(obposref_recs);
    colour = SCREEN_COLOUR;
    load_background_picture(1);
    load_palette_set(1);
    draw_box(0, 0, 200, 320, 0xf0);
    draw_text(game_text[915], colour, 24, 16, 0);
    text_wrap_width = 288;
    draw_text(game_text[916], colour, 64, 16, 1);
    draw_button(164, 100, 18, 120, colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    while (poll_button_click() == 0) {
        ;  /* VOID */
    }
}

#include <stdio.h>
#include <conio.h>
#include <malloc.h>
#include "game.h"

#define CELL_FREE 0xfc         /* a cell that is not set yet */
#define UNIT_TOTAL 80          /* records of unipos_recs and uniref_recs */
#define OBPOS_TOTAL 170        /* records of obposref_recs */


/*
 * @00035ee0: prepares the battle for the crew of slot `slot` in mission mode
 * 4, which has no second slot. Lays out a 5 by 5 grid in geodata_block[0]
 * (the blocks of the unit kind, one cell of kind 10, random cells in the
 * rest), clears the unit and object records, writes the files for the battle
 * and shows a text with the name of the unit until a button is clicked.
 */
void start_single_slot_battle(short slot)
{
    short i;
    short total;
    short width;
    short k;
    short colour;

    play_sound(0x88, 0x3f, 0xa0);
    width = 5;
    geodata_block[0].width = width;
    geodata_block[0].height = width;
    geodata_block[0].levels = 4;
    geodata_block[0].placed_count = 0;
    geodata_block[0].pass = 9;
    mission_state.mission_mode = 4;
    total = width * width;
    for (i = 0; i < total; i++) {
        geodata_block[0].cell[i] = CELL_FREE;
        geodata_block[0].flags[i] = 1;
    }

    /* the blocks of the unit itself, then one special cell */
    battle_unit_kind = craftlist[location[slot].unit].kind;
    place_on_grid(battle_unit_kind, 9);
    for (;;) {
        i = random_upto(4) * 5 + random_upto(3);
        if (geodata_block[0].cell[i] == CELL_FREE) {
            geodata_block[0].cell[i] = 10;
            break;
        }
    }
    for (k = 0; k < total; k++) {
        if (geodata_block[0].cell[k] == CELL_FREE) {
            geodata_block[0].cell[k] = random_upto(9);
        }
    }

    unipos_recs = _nmalloc(UNIT_TOTAL * 14);
    obposref_recs = _nmalloc(OBPOS_TOTAL * 16);
    uniref_recs = _nmalloc(UNIT_TOTAL * 124);
    if (unipos_recs == NULL || obposref_recs == NULL || uniref_recs == NULL) {
        printf(msg_no_mem_single_slot);
        getch();
    }
    for (i = 0; i < UNIT_TOTAL; i++) {
        unipos_recs[i].is_active = 0;
    }
    for (k = 0; k < UNIT_TOTAL; k++) {
        uniref_recs[k].unit_kind = -1;
    }
    for (k = 0; k < OBPOS_TOTAL; k++) {
        obposref_recs[k].kind = -1;
    }

    rebuild_slot_lists(slot);
    build_units_of_kind(14, 0);
    mission_state.field_4a = 0;
    mission_state.first_slot = slot;
    mission_state.second_slot = 0xff;
    mission_state.mission_outcome = 0;
    mission_state.is_crash_site = 0;
    init_tables();
    save_geoscape_files();
    pending_action = 3;
    _nfree(uniref_recs);
    _nfree(unipos_recs);
    _nfree(obposref_recs);

    colour = 0x86;
    format_unit_text(slot);
    load_background_picture(0x10);
    load_palette_set(7);
    draw_box(0, 0, 0xc8, 0x140, 0xf0);
    draw_text(game_text[913], colour, 0x18, 0x10, 0);
    draw_text(game_text[246], colour, 0x28, 0x10, 0);
    draw_text(unit_text, colour, 0x28, -1, 0);
    text_wrap_width = 0x120;
    draw_text(game_text[914], colour, 0x40, 0x10, 1);
    draw_button(0xa4, 0x64, 0x12, 0x78, colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    while (poll_button_click() == 0) {
        ;
    }
}


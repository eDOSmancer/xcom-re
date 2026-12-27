#include <conio.h>
#include <malloc.h>
#include <stdio.h>
#include "game.h"

#define CELL_EMPTY 0xfc      /* cell not yet set */
#define CELL_RIGHT 0xff      /* the other three cells of a 2 x 2 block */
#define CELL_BELOW 0xfe
#define CELL_LAST 0xfd
#define UNIPOS_RECORDS 80
#define UNIREF_RECORDS 80
#define OBPOS_RECORDS 170


/*
 * @00035a60: prepares a battle in mission mode 3 between slot `unit`, whose
 * crew is placed first, and slot `base`. Lays out a 5 by 5 grid in
 * geodata_block[0]: a block of 2 by 2 cells, two single cells, up to three
 * more blocks (ten tries each) and random single cells in the rest. Then it
 * clears the unit and object records, writes the files for the battle and
 * shows a text with the name of the unit until a button is clicked.
 * Inferred from the registers (no store in the code): the start value of
 * `clicked`.
 */
void start_random_grid_battle(short base, short unit)
{
    short p;
    short cells;
    short colour;
    short clicked = 0;
    short k;
    short i;
    short width;
    short roll;

    width = 5;
    play_sound(0x84, 0x3f, 0xa0);
    geodata_block[0].width = width;
    geodata_block[0].height = width;
    geodata_block[0].levels = 2;
    geodata_block[0].pass = 4;
    geodata_block[0].placed_count = 0;
    mission_state.mission_mode = 3;

    cells = width * width;
    for (i = 0; i < cells; i++) {
        geodata_block[0].cell[i] = CELL_EMPTY;
        geodata_block[0].flags[i] = 1;
    }
    p = random_upto(width - 2) * width + random_upto(width - 2);
    geodata_block[0].cell[p] = 0;
    geodata_block[0].cell[p + 1] = CELL_RIGHT;
    geodata_block[0].cell[p + width] = CELL_BELOW;
    geodata_block[0].cell[p + width + 1] = CELL_LAST;
    k = 0;
    while (k != 2) {
        p = random_upto(cells - 1);
        if (geodata_block[0].cell[p] == CELL_EMPTY) {
            k++;
            geodata_block[0].cell[p] = 4;
        }
    }
    for (i = 0; i < width - 2; i++) {
        for (k = 0; k < 10; k++) {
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
    for (k = 0; k < cells; k++) {
        if (geodata_block[0].cell[k] == CELL_EMPTY) {
            roll = random_upto(100);
            if (roll > 60) {
                geodata_block[0].cell[k] = 7;
            } else {
                geodata_block[0].cell[k] = random_upto(6) + 5;
            }
        }
    }

    unipos_recs = _nmalloc(UNIPOS_RECORDS * 14);
    obposref_recs = _nmalloc(OBPOS_RECORDS * 16);
    uniref_recs = _nmalloc(UNIREF_RECORDS * 124);
    if (unipos_recs == NULL || obposref_recs == NULL || uniref_recs == NULL) {
        printf(msg_no_mem_random_grid);
        getch();
    }
    p = 0;
    while (p < UNIPOS_RECORDS) {
        unipos_recs[p].is_active = 0;
        p++;
    }
    for (p = 0; p < UNIREF_RECORDS; p++) {
        uniref_recs[p].unit_kind = -1;
    }
    for (k = 0; k < OBPOS_RECORDS; k++) {
        obposref_recs[k].kind = -1;
    }

    rebuild_slot_lists(unit);
    build_units_of_kind(13, location[base].unit);
    mission_state.field_4a = 0;
    mission_state.second_slot = base;
    mission_state.first_slot = unit;
    mission_state.mission_outcome = 0;
    mission_state.is_crash_site = 0;
    init_tables();
    save_geoscape_files();
    pending_action = 3;
    _nfree(uniref_recs);
    _nfree(unipos_recs);
    _nfree(obposref_recs);

    colour = 0x86;
    format_unit_text(unit);
    load_background_picture(1);
    load_palette_set(1);
    draw_box(0, 0, 200, 320, 0xf0);
    clicked = 0;
    if (settings.language == 1) {
        draw_text(game_text[245], colour, 24, 16, 1);
    } else {
        draw_text(game_text[245], colour, 24, 16, 0);
    }
    draw_text(game_text[246], colour, 40, 16, 0);
    draw_text(unit_text, colour, 40, -1, 0);
    text_wrap_width = 288;
    draw_text(game_text[247], colour, 64, 16, 1);
    draw_button(164, 100, 18, 120, colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    if (clicked == 0) {
        do {
            clicked = poll_button_click();
        } while (clicked == 0);
    }
}


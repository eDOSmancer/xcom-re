#include <conio.h>
#include <malloc.h>
#include <stdio.h>
#include "game.h"

#define PICTURE_BASE 1         /* picture drawn behind the base screen */
#define PALETTE_SET 1          /* palette set loaded for the screen */
#define CELL_COUNT 0x24        /* 36 cells of the base */
#define CELL_EMPTY 0x14        /* kind of a cell that cannot be used */
#define CELL_UNSET 0xff        /* value of a cell that is not set */
#define SLOT_COUNT 0x32        /* slots searched for the base */
#define SLOT_KIND 3            /* slot type that is searched for */
#define UNIPOS_SIZE 0x460      /* bytes of the unipos block */
#define OBPOS_SIZE 0xaa0       /* bytes of the obposref block */
#define UNIREF_SIZE 0x26c0     /* bytes of the uniref block */
#define UNIPOS_RECORDS 0x50    /* records of the unipos block */
#define UNIREF_RECORDS 0x50    /* records of the uniref block */
#define OBPOS_RECORDS 0xaa     /* records of the obposref block */

/* group of the craft in a slot */
static short slot_field_24(int slot)
{
    return craftlist[location[slot].unit].group;
}


/*
 * @000356a0: sets up the base screen for base `base`: draws its cells
 * from the base record, allocates the position blocks, saves the game
 * files, and shows the captions until a button is clicked. `arg` is
 * the slot of a craft; its kind and group go to build_units_of_kind.
 */
void load_base_screen(short base, short arg)
{
    short j;
    short i;
    short group;
    struct slot_entry *place;
    struct base_rec *rec;
    short colour;
    short row;
    short kind;
    short cell;

    rec = baselist;
    rec += base;
    play_sound(0x86, 0x3f, 0xa0);
    geodata_block[0].width = 6;
    geodata_block[0].height = 6;
    geodata_block[0].levels = 2;
    geodata_block[0].pass = 3;
    geodata_block[0].placed_count = 0;
    mission_state.mission_mode = 2;
    for (cell = 0; cell < CELL_COUNT; cell++) {
        block_cells[cell] = CELL_UNSET;
        block_cells[CELL_COUNT + cell] = 1;
    }
    for (row = 0; row < 6; row++) {
        for (j = 0; j < 6; j++) {
            i = rec->module[row][j];
            if (i != CELL_UNSET && rec->days_left[row][j] != 0) {
                i = CELL_EMPTY;
            } else if (i == CELL_UNSET || i == -1) {
                i = CELL_EMPTY;
            }
            block_cells[row * 6 + j] = i;
        }
    }
    unipos_recs = _nmalloc(UNIPOS_SIZE);
    obposref_recs = _nmalloc(OBPOS_SIZE);
    uniref_recs = _nmalloc(UNIREF_SIZE);
    if (unipos_recs == NULL || obposref_recs == NULL || uniref_recs == NULL) {
        printf(msg_no_mem_base);
        getch();
    }
    for (i = 0; i < UNIPOS_RECORDS; i++) {
        unipos_recs[i].is_active = 0;
    }
    for (i = 0; i < UNIREF_RECORDS; i++) {
        uniref_recs[i].unit_kind = -1;
    }
    for (j = 0; j < OBPOS_RECORDS; j++) {
        obposref_recs[j].kind = -1;
    }
    for (i = 0; i < SLOT_COUNT; i++) {
        place = &location[i];
        if (place->kind == SLOT_KIND && place->unit == base) {
            break;
        }
    }
    rebuild_slot_lists(i);
    kind = craftlist[location[arg].unit].kind;
    group = slot_field_24(arg);
    build_units_of_kind(kind, group);
    mission_state.field_4a = 0;
    mission_state.first_slot = i;
    mission_state.second_slot = CELL_UNSET;
    mission_state.mission_outcome = 0;
    mission_state.is_crash_site = 0;
    init_tables();
    save_geoscape_files();
    pending_action = 3;
    _nfree(uniref_recs);
    _nfree(unipos_recs);
    colour = 0x86;
    _nfree(obposref_recs);
    load_background_picture(PICTURE_BASE);
    load_palette_set(PALETTE_SET);
    draw_box(0, 0, 0xc8, 0x140, 0xf0);
    draw_text(game_text[242], colour, 0x18, 0x10, 0);
    draw_text(game_text[243], colour, 0x28, 0x10, 0);
    draw_text(baselist[base].name, colour, 0x28, -1, 0);
    text_wrap_width = 0x120;
    draw_text(game_text[244], colour, 0x40, 0x10, 1);
    draw_button(0xa4, 0x64, 0x12, 0x78, colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    while (poll_button_click() == 0) {
        ;
    }
}

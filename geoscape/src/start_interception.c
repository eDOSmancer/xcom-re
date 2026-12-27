#include <conio.h>
#include <malloc.h>
#include <stdio.h>
#include "game.h"

#define KIND_BIG 7             /* from this kind on the grid is 5 by 5 */
#define UNIT_TOTAL 80          /* records of unipos_recs and uniref_recs */
#define OBPOS_TOTAL 170        /* records of obposref_recs */

/* the kind of the craft in a slot */
static short slot_kind(short slot)
{
    return craftlist[location[slot].unit].kind;
}


/*
 * @000351b0: set up the data of a battle between two slots, then show a
 * summary screen with its texts and wait for a button. The grid is 4 by 4
 * blocks, 5 by 5 for a large craft in the second slot. The ground follows
 * from the world polygon under the second slot.
 * Inferred from the registers (no store in the code): the start value of
 * `distance`, as in start_slot_battle.
 */
void start_interception(short first, short second)
{
    short group;
    short colour;
    short size;
    unsigned char large;
    short distance = 0;
    short count;
    short shade;
    short done;
    short kind;
    short ground;
    short start;

    play_sound(0x83, 0x3f, 0xa0);
    kind = craftlist[location[second].unit].kind;
    large = kind >= KIND_BIG;
    size = large;
    size += 4;
    geodata_block[0].width = size;
    geodata_block[0].levels = 4;
    geodata_block[0].pass = 0;
    mission_state.mission_mode = 0;
    count = size * size;
    geodata_block[0].placed_count = 0;
    geodata_block[0].height = size;
    for (size = 0; size < count; size++) {
        geodata_block[0].cell[size] = -1;
        geodata_block[0].flags[size] = 1;
    }
    draw_world_entries(location[second].longitude, location[second].latitude);
    shade = world_recs[hit_value].shade;
    ground = shade_ground[shade];
    if (ground == 2 && location[second].latitude > -0x50) {
        ground = 0;
    }
    place_on_grid(kind, ground);
    place_on_grid(slot_kind(first), ground);
    run_geodata_pass(ground);
    unipos_recs = _nmalloc(UNIT_TOTAL * 14);
    obposref_recs = _nmalloc(OBPOS_TOTAL * 16);
    uniref_recs = _nmalloc(UNIT_TOTAL * 124);
    if (unipos_recs == NULL || obposref_recs == NULL || uniref_recs == NULL) {
        printf(msg_no_mem_interception);
        getch();
    }
    for (size = 0; size < UNIT_TOTAL; size++) {
        unipos_recs[size].is_active = 0;
    }
    for (count = 0; count < UNIT_TOTAL; count++) {
        uniref_recs[count].unit_kind = 0xff;
    }
    for (size = 0; size < OBPOS_TOTAL; size++) {
        obposref_recs[size].kind = -1;
    }
    rebuild_slot_lists(first);
    group = craftlist[location[second].unit].group;
    build_units_of_kind(kind, group);
    setup_globe_angles();
    start = location[first].longitude;
    if (start < time_longitude) {
        distance = time_longitude - start;
    } else {
        distance = start - time_longitude;
    }
    if (distance > 0x5a0) {
        distance = 0xb40 - distance;
    }
    mission_state.field_4a = 24 - distance / 60;
    if (distance % 60 > 30) {
        mission_state.field_4a--;
    }
    mission_state.second_slot = second;
    mission_state.mission_outcome = 0;
    mission_state.first_slot = first;
    mission_state.is_crash_site = location[second].kind == 5;
    init_tables();
    save_geoscape_files();
    pending_action = 3;
    _nfree(uniref_recs);
    _nfree(unipos_recs);
    _nfree(obposref_recs);
    done = 0;
    colour = 0x86;
    format_unit_text(first);
    load_background_picture(0x10);
    load_palette_set(1);
    draw_box(0, 0, 0xc8, 0x140, 0xf0);
    draw_text(game_text[236], colour, 0x28, 0x10, 0);
    print_decimal(location[second].value, colour, text_x, 0);
    draw_text(game_text[237], colour, 0x38, 0x10, 0);
    draw_text(unit_text, colour, 0x38, -1, 0);
    if (mission_state.is_crash_site == 1) {
        draw_text(game_text[238], colour, 0x18, 0x10, 0);
        text_wrap_width = 0x120;
        draw_text(game_text[239], colour, 0x48, 0x10, 1);
    } else {
        draw_text(game_text[240], colour, 0x18, 0x10, 0);
        text_wrap_width = 0x120;
        draw_text(game_text[241], colour, 0x48, 0x10, 1);
    }
    draw_button(0xa4, 0x64, 0x12, 0x78, colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    while (done == 0) {
        done = poll_button_click();
    }
}

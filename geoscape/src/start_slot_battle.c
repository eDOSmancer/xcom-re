#include <conio.h>
#include <malloc.h>

#include "game.h"

/* the kind of the craft in a slot */
static short slot_kind(short s)
{
    return craftlist[location[s].unit].kind;
}


/* the unit or base number of a slot */
static unsigned char location_unit(int slot)
{
    return location[slot].unit;
}


/*
 * @00036710: set up the data of a battle between two slots, then show a
 * summary screen with its texts and wait for a button. The crew of the
 * second slot is placed with the kind and group of its craft.
 * Inferred from the registers (no store in the code): the start value of
 * `distance`.
 */
void start_slot_battle(short first, short second)
{
    short i;
    short distance = 0;
    short colour;
    short kind;
    short group;

    play_sound(0x87, 0x3f, 0xa0);
    geodata_block[0].width = 5;
    geodata_block[0].height = 5;
    geodata_block[0].levels = 4;
    geodata_block[0].pass = 0;
    geodata_block[0].placed_count = 0;
    mission_state.mission_mode = 1;
    for (i = 0; i < 25; i++) {
        geodata_block[0].cell[i] = 0xff;
        geodata_block[0].flags[i] = 1;
    }
    kind = slot_kind(first);
    place_on_grid(kind, 5);
    run_geodata_pass(5);
    unipos_recs = _nmalloc(0x460);
    obposref_recs = _nmalloc(0xaa0);
    uniref_recs = _nmalloc(0x26c0);
    if (unipos_recs == NULL || obposref_recs == NULL || uniref_recs == NULL) {
        printf(msg_no_mem_slot_battle);
        getch();
    }
    for (i = 0; i < 80; i++) {
        unipos_recs[i].is_active = 0;
    }
    for (i = 0; i < 80; i++) {
        uniref_recs[i].unit_kind = 0xff;
    }
    for (i = 0; i < 170; i++) {
        obposref_recs[i].kind = -1;
    }
    rebuild_slot_lists(first);
    group = craftlist[location_unit(second)].group;
    kind = craftlist[location_unit(second)].kind;
    build_units_of_kind(kind, group);
    spawn_unit_group();
    setup_globe_angles();
    kind = location[first].longitude;
    if (kind < time_longitude) {
        distance = time_longitude - kind;
    } else {
        distance = kind - time_longitude;
    }
    if (distance > 0x5a0) {
        distance = 0xb40 - distance;
    }
    mission_state.field_4a = 24 - distance / 60;
    if (distance % 60 > 30) {
        mission_state.field_4a--;
    }
    mission_state.second_slot = second;
    mission_state.first_slot = first;
    mission_state.mission_outcome = 0;
    mission_state.is_crash_site = location[second].kind == 5;
    init_tables();
    save_geoscape_files();
    pending_action = 3;
    _nfree(uniref_recs);
    _nfree(unipos_recs);
    _nfree(obposref_recs);
    colour = 0x86;
    format_unit_text(first);
    load_background_picture(0x10);
    load_palette_set(3);
    draw_box(0, 0, 0xc8, 0x140, 0xf0);
    draw_text(game_text[249], colour, 0x28, 0x10, 0);
    print_decimal(location[second].value, colour, text_x, 0);
    draw_text(game_text[246], colour, 0x38, 0x10, 0);
    draw_text(unit_text, colour, 0x38, -1, 0);
    draw_text(game_text[250], colour, 0x18, 0x10, 0);
    text_wrap_width = 0x120;
    draw_text(game_text[251], colour, 0x48, 0x10, 1);
    draw_button(0xa4, 0x64, 0x12, 0x78, colour, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    while (poll_button_click() == 0) {
        ;
    }
}

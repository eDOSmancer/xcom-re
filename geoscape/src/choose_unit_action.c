#include "game.h"

/*
 * @00044880: the choice for the slot entry `entry_index` (linked to the slot
 * `slot`). Shows three buttons and acts on the click: button 1 detaches the
 * entry, button 2 sets the unit's time to half and makes it idle, button 3
 * takes the first free entry for the unit. Returns after button 3 has made
 * its entry.
 */
void choose_unit_action(short entry_index, short slot)
{
    struct slot_entry *entry;
    struct unit_rec *unit;
    unsigned char click;
    short i;
    short kind;

    entry = &location[entry_index];
    unit = &craftlist[entry->unit];
    draw_slot_info(entry_index);
    text_centre_x = 0x80;
    draw_text(game_text[386], 0xf0, 0x6c, 0x20, 0);
    draw_button(0x84, 0x10, 0x0c, 0xe0, 0x86, game_text[285]);
    draw_button(0x94, 0x10, 0x0c, 0xe0, 0x86, game_text[287]);
    draw_button(0xa4, 0x10, 0x0c, 0xe0, 0x86, game_text[387]);
    copy_to_screen(1);
    wait_for_flag();
    do {
        click = poll_button_click();
    } while (click == 0);
    init_counters();
    if (click <= 3 && (unit->active == 1 || unit->active == 3)) {
        if (location[unit->slot].kind == 7) {
            location[unit->slot].kind = 0;
        }
    }
    switch (click) {
    case 1:
        /* the original tests the button again here (cmp bl, bl) */
        if (click == 1) {
            detach_slot(entry_index);
        }
        break;
    case 2:
        kind = unit->kind;
        unit->speed = unit_kind_table[kind].max_speed / 2;
        unit->active = 0;
        entry->is_detached = 0;
        break;
    case 3:
        for (i = 0; i < 50; i++) {
            if (location[i].kind == 0) {
                unit->active = 1;
                unit->slot = i;
                location[i].kind = 7;
                location[i].longitude = location[slot].longitude;
                location[i].latitude = location[slot].latitude;
                location[i].is_hidden = 0;
                location[i].is_detached = 0;
                location[i].value = next_location_value;
                next_location_value++;
                return;
            }
        }
    }
}

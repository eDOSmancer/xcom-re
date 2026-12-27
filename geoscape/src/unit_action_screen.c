#include "game.h"

/* the craft record behind a slot (expanded in place) */
static struct unit_rec *craft_of(int slot)
{
    int u;

    u = location[slot].unit;
    return &craftlist[u];
}


/*
 * @0003b970: the action screen of one slot. Draws the four buttons, waits for
 * a click and acts on it: button 1 detaches the slot, button 2 records it in
 * pending_action and slot_index, button 3 puts the unit in state 2 with half
 * the time of its entry in unit_kind_table.
 */
void unit_action_screen(short slot)
{
    struct slot_entry *entry;
    struct unit_rec *unit;
    short kind;
    unsigned char click;
    int n;

    entry = &location[slot];
    unit = craft_of(slot);
    draw_slot_info(slot);
    draw_button(0x74, 0x20, 0x0c, 0xc0, 0x86, game_text[285]);
    draw_button(0x84, 0x20, 0x0c, 0xc0, 0x86, game_text[286]);
    draw_button(0x94, 0x20, 0x0c, 0xc0, 0x86, game_text[287]);
    draw_button(0xa4, 0x20, 0x0c, 0xc0, 0x86, game_text[50]);
    copy_to_screen(1);
    wait_for_flag();
    do {
        click = poll_button_click();
    } while (click == 0);
    init_counters();
    if ((click == 1 || click == 3)
        && (unit->active == 1 || unit->active == 3)) {
        n = unit->slot;
        if (location[n].kind == 7) {
            location[n].kind = 0;
        }
    }
    if (unit->is_detached == 0) {
        if (click == 1) {
            detach_slot(slot);
            entry->is_detached = 1;
        }
        if (click == 2) {
            slot_index = slot;
            pending_action = 1;
        } else if (click == 3) {
            kind = unit->kind;
            unit->speed = unit_kind_table[kind].max_speed / 2;
            unit->altitude = 2;
            unit->active = 0;

            entry->is_detached = 0;
        }
    }
}

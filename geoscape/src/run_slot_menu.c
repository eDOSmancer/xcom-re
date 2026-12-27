#include "game.h"

/*
 * @00041f40: the slot menu: shows the picture and four buttons, waits for
 * a click and carries out the choice for the slot's unit. mode selects the
 * third button's text, and a choice of 3 is kept only when mode is 0.
 */
void run_slot_menu(short mode, short slot)
{
    unsigned char clicked = 0;
    short unit;
    struct slot_entry *entry;
    short kind;

    unit = location[slot].unit;
    load_background_picture(12);
    load_palette_set(5);
    draw_box(0x20, 0x20, 0x78, 0x100, 0xf0);
    text_centre_x = 0xa0;
    draw_text(game_text[366], 0xf0, 0x30, 0, 0);
    draw_button(0x48, 0x46, 0xc, 0xb4, 0x86, game_text[285]);
    draw_button(0x58, 0x46, 0xc, 0xb4, 0x86, game_text[286]);
    if (mode != 0) {
        draw_button(0x68, 0x46, 0xc, 0xb4, 0x86, game_text[367]);
    } else {
        draw_button(0x68, 0x46, 0xc, 0xb4, 0x86, game_text[368]);
    }
    draw_button(0x78, 0x46, 0xc, 0xb4, 0x86, game_text[287]);
    copy_to_screen(1);
    if (craftlist[unit].active == 1) {
        entry = &location[craftlist[unit].slot];
        if (entry->kind == 7) {
            entry->kind = 0;
        }
    }
    wait_for_flag();
    while (clicked == 0) {
        clicked = poll_button_click();
    }
    init_counters();
    switch (clicked) {
    case 1:
        detach_slot(slot);
        break;
    case 2:
        slot_index = slot;
        pending_action = 1;
        craftlist[unit].active = 0;
        break;
    case 3:
        location[slot].travel_time = 30000 / craftlist[unit].speed;
        if (mode == 0) {
            craftlist[unit].active = 3;
        }
        break;
    case 4:
        kind = craftlist[unit].kind;
        craftlist[unit].speed = unit_kind_table[kind].max_speed / 2;
        craftlist[unit].active = 0;
        location[slot].is_detached = 0;
        break;
    }
}

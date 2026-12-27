#include "game.h"

/*
 * @0003a730: shows the members of the slot `slot`: a box with a title,
 * one line for each unit in the slot (the first 0x32 entries, up to
 * y 0x80), then the button. Waits for the click.
 */
void draw_slot_members(short slot)
{
    struct slot_entry *entry;
    short y;
    short i;
    short done = 0; /* the original tests it after the wait */
    unsigned char row;

    y = 0x54;
    load_background_picture(1);
    load_palette_set(1);
    draw_box(0x28, 0x20, 0x78, 0xc0, 0x8b);
    build_slot_label(slot);
    text_centre_x = 0x80;
    if (settings.language == 0) {
        draw_text(slot_label, 0x8b, 0x36, 0, 0);
    } else {
        draw_text(slot_label, 0x8b, 0x36, 0, 1);
    }
    text_centre_x = 0x80;
    draw_text(game_text[799], 0xf0, 0x4a, 0, 1);
    entry = location;
    for (i = 0; i < 0x32; i++, entry++) {
        if (y < 0x80 && entry->kind == 2) {
            if (craftlist[entry->unit].slot == slot) {
                build_slot_label(i);
                text_centre_x = 0x80;
                row = (unsigned char)y;
                draw_text(slot_label, 0xf0, row, 0, 1);
                y += 8;
            }
        }
    }
    draw_button(0x87, 0x30, 0x10, 0xa0, 0x86, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    if (done == 0) {
        do {
            /* VOID */
        } while (poll_button_click() == 0);
    }
}

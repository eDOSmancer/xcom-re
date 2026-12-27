#include <string.h>
#include "game.h"

/*
 * @00044670: asks about the unit that is linked to slot `slot` (kind 2, with
 * its unit active). Shows the message with the value of the slot, waits for
 * a click, then calls choose_unit_action for every such slot. Does nothing
 * when no slot is linked to `slot`.
 */
void confirm_slot_release(short slot)
{
    char text[12];
    short i;
    short found;
    struct slot_entry *entry;
    short click;
    short state;
    short colour;
    struct unit_rec *unit;

    found = 0;
    for (i = 0, entry = location; i < 50; i++, entry++) {
        if (entry->kind == 2) {
            state = craftlist[entry->unit].active;
            if ((state == 1 || state == 3)
                && craftlist[entry->unit].slot == slot) {
                found = 1;
                break;
            }
        }
    }
    if (found == 0) {
        return;
    }
    colour = 0x86;
    strcpy(text, game_text[236]);

    load_background_picture(0xf);
    load_palette_set(8);
    draw_box(0x30, 0x20, 0x68, 0xc0, (unsigned char)colour);
    strcat(text, format_decimal(location[slot].value));

    text_centre_x = 0x80;
    draw_text(text, (unsigned char)colour, 0x48, 0, 0);
    text_centre_x = 0x80;
    draw_text(game_text[385], (unsigned char)colour, 0x58, 0, 0);
    draw_button(0x70, 0x62, 0x0c, 0x3c, 0x86, game_text[77]);
    copy_to_screen(1);
    wait_for_flag();
    do {
        click = poll_button_click();
    } while (click == 0);
    init_counters();
    for (i = 0, entry = location; i < 50; i++, entry++) {
        if (entry->kind == 2) {
            if ((craftlist[entry->unit].active == 1
                    || craftlist[entry->unit].active == 3)
                && craftlist[entry->unit].slot == slot) {
                choose_unit_action(i, slot);
            }
        }
    }
    init_counters();
}

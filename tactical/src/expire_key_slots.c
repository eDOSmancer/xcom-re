#include <i86.h>
#include "game.h"

/*
 * @00029bc0: end-of-turn pass over the key slots: for each slot in use
 * (with bit_3 set) that belongs to the side on turn, the unit's counter
 * stun goes down; when it has run out the slot is released, and if
 * the entry has no side a message box is shown and waits for a click.
 */
void expire_key_slots(void)
{
    short colour = 16;
    short i;
    short n;
    short k;
    short total;
    short clicked = 0;
    struct entry14 *entry;
    struct battle_unit *unit;

    for (i = 0; i < 170; i++) {
        if (key_slots[i].kind != -1 && key_slots[i].bit_3) {
            n = key_slots[i].rounds_or_fuse;
            entry = &entries[n];
            unit = entry->source;
            if (entry->side == active_side) {
                if (unit->stun > 0) {
                    unit->stun--;
                }
                total = 0;
                for (k = 0; k < 6; k++) {
                    total += unit->wounds[k];
                }
                if (unit->stun < unit->health - total) {
                    place_entry_on_slot_cell(i, entry, unit);
                } else if (total >= unit->health) {
                    key_slots[i].kind = -1;
                    turn_entry_into_slots(n);
                    if (entry->side == 0) {
                        draw_nested_frame(48, 30, 88, 260, 1);
                        text_centre_x = 160;
                        draw_text(unit->name + 1, (unsigned char)colour,
                                     64, 80, 0);
                        text_centre_x = 160;
                        draw_text(game_text[109], (unsigned char)colour,
                                     80, 80, 0);
                        draw_button(112, 100, 18, 120, (unsigned char)colour,
                                     game_text[77]);
                        copy_to_screen(1);
                        wait_for_flag();
                        while (clicked == 0) {
                            clicked = click_box_under_mouse();
                        }
                    }
                } else {
                    unit->health -= total;
                }
            }
        }
    }
}

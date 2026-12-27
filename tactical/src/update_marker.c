#include "game.h"

#define FIRST_VALUE 0x22 /* the values from here to LAST_VALUE are looked up */
#define LAST_VALUE 0x31
#define NO_VALUE 0xff

/*
 * @000346e0: take left_hand of the active unit when which is 0, else
 * right_hand. A value from 0x22 to 0x31 that is not marked in item_known, on
 * an entry without bit_6, while active_side is 0, sets the result code
 * step_result to 10 and stops. Otherwise, unless the value and the unit's
 * attack_index are both NO_VALUE, build_action_rows is called, mouse_check_due
 * is cleared and screen_mode is set to 4.
 */
void update_marker(short which)
{
    short value;

    if (which != 0) {
        value = current_unit->right_hand;
    } else {
        value = current_unit->left_hand;
    }
    if (value >= FIRST_VALUE && value <= LAST_VALUE
        && mission_state.item_known[value - FIRST_VALUE] == 0
        && current_entry->bit_6 == 0
        && active_side == 0) {
        step_result = 10;
        return;
    }
    if (value != NO_VALUE || current_unit->attack_index != NO_VALUE) {
        build_action_rows(which);
        mouse_check_due = 0;
        screen_mode = 4;
    }
}

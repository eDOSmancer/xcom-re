#include "game.h"

/*
 * @000313d0: when the mouse is inside the box x 32..56, y 236..319 and
 * two values are picked (held_item_right, held_item_left), store them in the
 * fields 0x36 and 0x35 of the current unit (if both are still 255) and
 * charge 8 of its time_units; without 8 left only step_result is set to 1.
 * Both picked values go to two key slots and are cleared.
 */
void pick_pair_drop(void)
{
    if (left_clicks_taken & (held_item_right != -1) & (item_in_hand == 0)
            && held_item_left != -1
            && saved_click_y >= 32 && saved_click_y <= 56
            && saved_click_x >= 236 && saved_click_x <= 319) {
        if (shown_unit->left_hand == 255
                && shown_unit->right_hand == 255) {
            if (shown_unit->time_units >= 8) {
                shown_unit->time_units -= 8;
                shown_unit->right_hand = held_item_right;
                shown_unit->left_hand = held_item_left;
                key_slots[held_slot].hand =
                    find_list_record(2, moved_entry, held_item_right);
                key_slots[held_pair_slot].hand =
                    find_list_record(3, moved_entry, held_item_left);
                key_slots[held_slot].entry_index = moved_entry;
                key_slots[held_pair_slot].entry_index = moved_entry;
                key_slots[held_pair_slot].key = -1;
                key_slots[held_pair_slot].is_shown = 1;
                held_item_left = -1;
                held_item_rounds = -1;
                key_slots[held_slot].kind = held_item_right;
                held_item_right = -1;
                if (screen_mode == 2) {
                    place_entry_items(1, moved_entry, shown_entry);
                } else {
                    place_entry_items(0, moved_entry, shown_entry);
                }
            } else {
                step_result = 1;
            }
        }
    }
}

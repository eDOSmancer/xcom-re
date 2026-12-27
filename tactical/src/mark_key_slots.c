#include "game.h"

/*
 * @00038ae0: go through the 170 key slots. A slot in use whose key is the
 * current one and whose flag is 0 or 1 gets the origin of the path, no key,
 * the ground level of that cell, and bit 0 or bit 1 set according to the
 * global flag. Afterwards the current unit's two marks are set to 0xff.
 */
void mark_key_slots(void)
{
    short i;
    struct key_slot *slot;

    for (i = 0, slot = key_slots; i < 170; i++, slot++) {
        if (slot->kind != -1 && slot->entry_index == current_index &&
            (slot->hand == 0 || slot->hand == 1)) {
            slot->cell[0] = current_y;
            slot->cell[1] = current_x;
            slot->cell[2] = current_z;
            slot->entry_index = -1;
            slot->field_09[2] = cell_ground_level(slot->cell[0],
                                                  slot->cell[1],
                                                  (signed char)current_z);
            if (active_side == 0) {
                slot->is_marked = 1;
            } else {
                slot->is_flagged = 1;
            }
        }
    }
    current_unit->left_hand = 0xff;
    current_unit->right_hand = 0xff;
}

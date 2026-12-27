#include "game.h"

#define SLOT_COUNT 170     /* slots in key_slots */
#define FREE_CELLS 25      /* 0x19: the cells that the other slots may take */
#define ACTION_COST 6      /* taken from the unit's time_units when placed */

/*
 * @000187a0: place the key slot index on the cell current_y, current_x,
 * current_z when it has no key yet and the cells of its item kind are
 * free: the slot then gets the key current_index and kind 2, and the unit pays
 * ACTION_COST. Returns 0 when placed, 1 when the slot is not at that cell or
 * already has a key, 2 when the unit has too little left, 3 when the cells
 * of the other slots with the same key leave no room.
 */
short place_slot_on_cell(short index)
{
    short i;
    short free_cells;
    struct key_slot *other;
    struct key_slot *slot;
    short result;

    slot = &key_slots[index];
    free_cells = FREE_CELLS;
    result = 0;
    if (slot->cell[0] == current_y && slot->cell[1] == current_x
            && slot->cell[2] == current_z && slot->entry_index == -1) {
        if (current_unit->time_units >= ACTION_COST) {
            other = key_slots;
            for (i = 0; i < SLOT_COUNT; other++, i++) {
                if (other->kind != -1 && other->entry_index == current_index) {
                    free_cells = free_cells - item_kinds[other->kind].span_x
                            * item_kinds[other->kind].span_y;
                }
            }
            if (free_cells >= item_kinds[slot->kind].span_x
                    * item_kinds[slot->kind].span_y) {
                slot->entry_index = current_index;
                slot->hand = 2;
                current_unit->time_units -= ACTION_COST;
            } else {
                result = 3;
            }
        } else {
            result = 2;
        }
    } else {
        result = 1;
    }
    return result;
}

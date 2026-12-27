#include "game.h"

#define SLOT_COUNT      170     /* slots in key_slots */
#define SLOT_FREE       (-1)
#define SLOT_NONE       (-1)    /* entry_index and key of a slot with no key */

/*
 * @00022a00: for each slot in use whose entry_index and key are both -1, read
 * the grid cell at the slot's position (cell: x, y, z as signed bytes).
 * If the cell is flagged with a value above the threshold of the slot's item
 * kind (battle_item_kind break_damage), the slot is freed. Returns nothing.
 */
void free_slots_above_cell_threshold(void)
{
    short i;
    struct key_slot *slot;
    unsigned char *cell;

    slot = key_slots;
    for (i = 0; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != SLOT_FREE && slot->entry_index == SLOT_NONE
            && slot->key == SLOT_NONE) {
            cell = (unsigned char *)grid_cell_address(slot->cell[1],
                slot->cell[0], slot->cell[2]);
            if (*cell != 0
                && *cell > item_kinds[slot->kind].break_damage) {
                slot->kind = SLOT_FREE;
            }
        }
    }
}

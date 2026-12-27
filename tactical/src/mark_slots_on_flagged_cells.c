#include "game.h"

/*
 * @0004a3e0: for each key slot that is in use and has no key (entry_index is
 * -1), set mark bits 0 and 1 of the slot when its cell in the grid is
 * flagged (bit 2 of the flag map). A slot that already has both mark bits
 * is left alone. The flag map pointer is kept in a register and stored back
 * unchanged at the end.
 */
void mark_slots_on_flagged_cells(void)
{
    short i;
    short cell;
    struct key_slot *slot;

    slot = key_slots;
    for (i = 0; i < 170; i++) { /* 170 slots, key_slots */
        if (slot->kind != -1 && slot->entry_index == -1) {
            if (slot->is_marked == 0 || slot->is_flagged == 0) {
                cell = slot->cell[2] * level_cells
                     + slot->cell[0] * grid_width
                     + slot->cell[1];
                if ((seemap[cell] & 4) != 0) {
                    slot->is_marked = 1;
                    slot->is_flagged = 1;
                }
            }
        }
        slot++;
    }
}

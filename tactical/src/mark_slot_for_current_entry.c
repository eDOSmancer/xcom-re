#include "game.h"

/*
 * @00018970: when the active unit current_unit has more than 3 in time_units,
 * take the first key slot whose entry_index is current_index, not yet
 * taken and not free, and mark it 2. Then clear hand of the given slot,
 * copy its kind to the unit's right_hand and take 3 from time_units.
 * Returns 0. The parameter is reused as the loop counter after the slot
 * pointer has been taken from it.
 */
int mark_slot_for_current_entry(short slot)
{
    int result = 0;
    struct key_slot *ks;
    struct key_slot *p;

    ks = &key_slots[slot];
    if (current_unit->time_units > 3) {
        for (slot = 0, p = key_slots; slot < 170; slot++, p++) {
            if (p->kind != -1 &&
                p->entry_index == current_index &&
                p->hand == 0) {
                p->hand = 2;
                break;
            }
        }
        ks->hand = 0;
        current_unit->right_hand = ks->kind;
        current_unit->time_units -= 3;
    }
    return result;
}

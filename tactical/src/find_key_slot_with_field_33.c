#include "game.h"

#define KEY_SLOT_COUNT 170

/*
 * @0001a440: index of the first key slot that is in use, has entry_index equal
 * to current_index (the current entry) and whose item kind has field_33
 * equal to 1.
 * Returns 0xffff (-1) when no slot matches.
 */
short find_key_slot_with_field_33(void)
{
    short index = -1;
    short i;
    struct key_slot *slot;

    slot = key_slots;
    for (i = 0; i < KEY_SLOT_COUNT; i++) {
        if (slot->kind != -1 && slot->entry_index == current_index
                && item_kinds[slot->kind].field_33 == 1) {
            index = i;
            break;
        }
        slot++;
    }
    return index;
}

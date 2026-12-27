#include "game.h"

#define KEY_SLOT_COUNT 170

/*
 * @00019a80: index of the first key slot that is in use, has entry_index equal
 * to current_index (the current entry) and whose item kind has trigger_mode 1.
 * Returns 0xffff (-1) when no slot matches.
 */
short find_current_key_slot(void)
{
    short index = -1;
    short i;
    struct key_slot *slot;

    slot = key_slots;
    for (i = 0; i < KEY_SLOT_COUNT; i++) {
        if (slot->kind != -1 && slot->entry_index == current_index
                && item_kinds[slot->kind].trigger_mode == 1) {
            index = i;
            break;
        }
        slot++;
    }
    return index;
}

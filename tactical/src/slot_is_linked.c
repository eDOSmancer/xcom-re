#include "game.h"

#define SLOT_COUNT 170

/*
 * @00018ab0: returns 1 when the item kind of key slot slot_no has table_index
 * other than -1; otherwise 1 when a used slot with the same key has
 * rounds_or_fuse set; otherwise 0.
 */
short slot_is_linked(short slot_no)
{
    short i;
    int found;
    struct key_slot *slot;

    found = 0;
    slot = key_slots + slot_no;
    if (item_kinds[slot->kind].table_index != -1) {
        found = 1;
    } else {
        slot = key_slots;
        for (i = 0; i < SLOT_COUNT; i++, slot++) {
            if (slot->kind != -1 && slot->key == slot_no
                && slot->rounds_or_fuse != 0) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

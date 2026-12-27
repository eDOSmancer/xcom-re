#include "game.h"

#define SLOT_COUNT      170     /* slots in key_slots */
#define SLOT_FREE       (-1)
#define SLOT_MARKED     2       /* entry_index of a kept slot */

/*
 * @00018b20: find the first used slot whose key is the argument. If its
 * rounds_or_fuse is non-zero the slot is kept: its key is cleared and it is
 * marked. Otherwise the slot is freed. Returns 1 if a slot was found,
 * 0 if not. The caller ignores the result.
 */
int retire_slot(short key)
{
    struct key_slot *slot;
    short i;
    int found;

    found = 0;
    slot = key_slots;
    for (i = 0; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != SLOT_FREE && slot->key == key) {
            if (slot->rounds_or_fuse != 0) {
                slot->key = SLOT_FREE;
                slot->entry_index = SLOT_MARKED;
            } else {
                slot->kind = SLOT_FREE;
            }
            found = 1;
            break;
        }
    }
    return found;
}

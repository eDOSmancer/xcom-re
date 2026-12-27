#include "game.h"

/*
 * @00024c60: return the index of the first free key slot (kind is -1),
 * or -1 when all 170 slots are in use.
 */
short find_free_key_slot(void)
{
    short index = -1;
    struct key_slot *slot;
    short i;

    slot = key_slots;
    for (i = 0; i < 170; i++, slot++) { /* 170 slots, key_slots */
        if (slot->kind == -1) {
            index = i;
            break;
        }
    }
    return index;
}

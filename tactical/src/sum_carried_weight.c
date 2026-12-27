#include "game.h"

/*
 * @00029f70: the sum of weight of the item kinds of every used slot
 * whose entry_index equals the given value.
 */
short sum_carried_weight(short key)
{
    short total;
    short i;
    struct key_slot *slot;

    total = 0;
    slot = key_slots;
    for (i = 0; i < 170; i++) {
        if (slot->kind != -1 && slot->entry_index == key) {
            total += item_kinds[slot->kind].weight;
        }
        slot++;
    }
    return total;
}

#include "game.h"

#define LIST_SIZE 50
#define SLOT_COUNT 170

/*
 * @00018680: fill flagged_slot_list with the numbers of up to 50 key slots
 * that are in use, have no key (entry_index is -1) and have is_flagged set.
 * The rest of the list is set to -1.
 */
void collect_flagged_slots(void)
{
    short i;
    short count;
    struct key_slot *slot;

    for (i = 0; i < LIST_SIZE; i++) {
        flagged_slot_list[i] = -1;
    }
    count = 0;
    slot = key_slots;
    for (i = 0; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != -1 && slot->entry_index == -1
            && slot->is_flagged != 0) {
            flagged_slot_list[count] = i;
            count++;
            if (count == LIST_SIZE) {
                return;
            }
        }
    }
}

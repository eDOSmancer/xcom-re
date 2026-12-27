#include "game.h"

#define SLOT_COUNT 170

/* Does the item kind list `type` in one of its three type fields? */
static int kind_lists_type(struct battle_item_kind *kind, short type)
{
    return kind->ammo_1 == type || kind->ammo_2 == type ||
           kind->ammo_3 == type;
}


/*
 * @0001a4b0: find a used key slot for slot number target. The first slot
 * whose key is target ends the search. Otherwise the last slot that has
 * entry_index equal to current_index and a kind that the item kind of
 * target lists counts. Returns its number, or -1 when there is none.
 */
short find_linked_slot(short target)
{
    struct key_slot *slot;
    struct battle_item_kind *kind;
    short i;
    short found;

    found = -1;
    slot = key_slots + target;
    kind = item_kinds + slot->kind;
    for (i = 0, slot = key_slots; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != -1) {
            if (slot->key == target) {
                found = i;
                break;
            }
            if (slot->entry_index == current_index) {
                if (kind_lists_type(kind, slot->kind)) {
                    found = i;
                }
            }
        }
    }
    return found;
}

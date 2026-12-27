#include "game.h"

#define SLOT_COUNT 170

/* Does the item kind list `type` in one of its three type fields? */
static int kind_lists_type(struct battle_item_kind *kind, short type)
{
    return kind->ammo_1 == type || kind->ammo_2 == type ||
           kind->ammo_3 == type;
}


/*
 * @000189f0: give the key slot `key` to the current unit.
 */
short give_key_slot(short key)
{
    struct battle_item_kind *kind;
    struct key_slot *slot;
    struct key_slot *own;
    short i;
    short type;
    short done;

    done = 0;
    if (current_unit->time_units >= 0xf) {
        own = key_slots;
        own += key;
        kind = &item_kinds[own->kind];
        for (i = 0, slot = key_slots; i < SLOT_COUNT; i++, slot++) {
            type = slot->entry_index;
            if (current_index == type) {
                type = slot->kind;
                if (type != -1) {
                    if (kind_lists_type(kind, type) && slot->key == -1) {
                        retire_slot(key);
                        done = 1;
                        current_unit->time_units -= 0xf;
                        slot->key = key;
                        break;
                    }
                }
            }
        }
    }
    return done;
}

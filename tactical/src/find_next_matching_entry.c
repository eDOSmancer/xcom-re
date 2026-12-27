#include "game.h"

/*
 * @000345d0: searches the 80 entries of entries after start, wrapping
 * round, for an entry that is not a secondary entry of a group and has no
 * flag set. Its key slots (key_slots, up to 170) are matched against
 * the entry; a slot whose item kind (item_kinds) has no free mark and
 * lists kind in ammo_1 or ammo_2 sets the flag, and kind in ammo_3
 * returns the entry at once. Returns the entry index, or -1 if none.
 */
short find_next_matching_entry(short cur, short kind)
{
    short first;
    short found = 0;
    short k;
    struct entry14 *entry;
    struct key_slot *slot;
    struct battle_item_kind *item;

    cur++;
    if (cur == 0x50) {
        cur = 0;
    }
    first = cur;
    entry = &entries[cur];
    do {
        if (entry->is_active != 0 && entry->side == 0 &&
            entry->in_group == 0) {
            for (k = 0, slot = key_slots; k < 170; k++, slot++) {
                if (slot->kind != -1 && slot->entry_index == cur) {
                    item = &item_kinds[slot->kind];
                    if (item->is_gun != 0 && item->table_index == -1) {
                        if (kind == item->ammo_1) {
                            found = 1;
                        }
                        if (kind == item->ammo_2) {
                            found = 1;
                        }
                        if (item->ammo_3 == kind) {
                            return cur;
                        }
                        if (found != 0) {
                            break;
                        }
                    }
                }
            }
        }
        if (found != 0) {
            break;
        }
        cur++;
        entry++;
        if (cur == 0x50) {
            entry = entries;
            cur = 0;
        }
    } while (cur != first);
    if (found == 0) {
        cur = -1;
    }
    return cur;
}

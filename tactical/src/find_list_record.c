#include "game.h"

#define KEY_SLOTS 170
#define NO_SLOT 0xff     /* first byte behind the last record of a list */
#define RECORD_BYTES 4   /* a record: x, y, mode, unused */

/*
 * @000344b0: the number of the first record in the slot list of unit entry
 * `entry` that has the given mode, whose grid the list covers for an item
 * of this kind, and that is_cell_free_for_kind finds free; -1 if there is
 * none. For that last test the key slots of the unit are marked as shown when
 * their item kind has no is_ammo or the slot has no key.
 */
short find_list_record(short mode, short entry, short kind)
{
    short result = -1;
    unsigned char *list;
    struct key_slot *slot;
    short i;
    short n;
    unsigned char *record;
    struct entry14 *own;

    own = entries;
    own += entry;
    list = record = slot_rows[own->source->torso_part];
    n = 0;
    while (*record != NO_SLOT) {
        if (record[2] == mode && grid_covered(kind, n, list) != 0) {
            for (slot = key_slots, i = 0; i < KEY_SLOTS; i++, slot++) {
                if (slot->kind != -1) {
                    slot->is_shown = 0;
                    if (slot->entry_index == entry
                        && (item_kinds[(short)slot->kind].is_ammo == 0
                            || slot->key == -1)) {
                        slot->is_shown = 1;
                    }
                }
            }
            if (is_cell_free_for_kind(kind, n, list, 1) != 0) {
                result = n;
                break;
            }
        }
        n++;
        record += RECORD_BYTES;
    }
    return result;
}

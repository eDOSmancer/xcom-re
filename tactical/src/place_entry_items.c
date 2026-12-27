#include "game.h"

/*
 * @00030cf0: search the key slots, starting at slot slot_search_start and
 * wrapping once, for a place for the entry `entry`: clear is_shown of every
 * slot first, then mark (is_shown) the slots that belong to the entry and take
 * a slot without an entry whose cell is `list` (mode non-zero) or whose
 * is_marked is set, trying the pairs at panel_entries for it. The first slot
 * that stays unmarked goes to first_unshown_slot.
 */
void place_entry_items(short mode, short entry, unsigned char *list)
{
    short i;
    struct key_slot *slot;
    short j;
    short k;
    short n;
    short wrapped;
    short found;
    short kd;
    unsigned char *p;

    wrapped = 0;
    for (i = 0, slot = key_slots; i < 170; i++, slot++) {
        slot->is_shown = 0;
    }
    first_unshown_slot = -1;
    k = slot_search_start;
    slot = &key_slots[k];
    for (j = 0; j < 170; j++, k++, slot++) {
        if (k == 170) {
            slot = key_slots;
            k = 0;
            wrapped = 1;
        }
        if (slot->kind != -1 && slot->kind < 58) {
            if (slot->entry_index == entry) {
                kd = slot->kind;
                if (item_kinds[kd].is_ammo == 0
                        || slot->key == -1) {
                    slot->is_shown = 1;
                }
            }
            if (slot->entry_index == -1) {
                found = 0;
                if (mode != 0) {
                    if (list[0] == (unsigned char)slot->cell[0]
                            && list[1] == (unsigned char)slot->cell[1]
                            && list[2] == (unsigned char)slot->cell[2]) {
                        found = 1;
                    }
                } else if (slot->is_marked) {
                    found = 1;
                }
                if (slot->key == -1 && found != 0 && wrapped == 0
                        && (item_kinds[(kd = slot->kind)].is_ammo == 0
                            || slot->key == -1)) {
                    n = 0;
                    p = panel_entries;
                    while (*p != 255) {
                        if (grid_covered((short)slot->kind, n,
                                         panel_entries) != 0
                                && is_cell_free_for_kind((short)slot->kind, n,
                                                panel_entries, 0) != 0) {
                            slot->hand = n;
                            slot->is_shown = 1;
                            break;
                        }
                        n++;
                        p += 4;
                    }
                    if (!slot->is_shown && first_unshown_slot == -1) {
                        first_unshown_slot = k;
                    }
                }
            }
        }
    }
}

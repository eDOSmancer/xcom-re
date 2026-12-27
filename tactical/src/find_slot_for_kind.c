#include "game.h"

/*
 * @000456e0: look for a key slot of item kind `kind` that carries the key
 * current_index. Its table entry (chosen by the active unit's torso_part and
 * the slot's hand) must read 2 when mode is set, 3 when it is not. For the
 * first slot that passes, a kind whose table_index is -1 with is_gun set
 * takes the flag of the slot that holds its number; the result is that
 * flag, 0 when no slot holds it, or -1 when no slot passes.
 */
short find_slot_for_kind(short kind, short mode)
{
    short result;
    short i;
    short j;
    struct key_slot *slot;
    struct battle_item_kind *item;
    unsigned char *row;

    result = -1;
    slot = key_slots;
    for (i = 0; i < 170; i++, slot++) {
        if (slot->kind == kind && slot->entry_index == current_index) {
            row = slot_rows[(short)current_unit->torso_part];
            if (mode != 0) {
                if (row[slot->hand * 4 + 2] == 2) {
                    /* GOTO: shared block after both tests */
                    goto found;
                }
                continue;
            }
            if (row[slot->hand * 4 + 2] != 3) {
                continue;
            }
        found:
            item = &item_kinds[kind];
            if (item->table_index == -1 && item->is_gun != 0) {
                result = 0;
                slot = key_slots;
                for (j = 0; j < 170; j++) {
                    if (slot->kind != -1 && slot->key == i) {
                        result = slot->rounds_or_fuse;
                        break;
                    }
                    slot++;
                }
            }
            break;
        }
    }
    return result;
}

#include "game.h"

#define SLOTS 170           /* key slots */
#define ENTRIES 80          /* entries of entries */
#define NO_OWNER (-1)
#define KINDS 6             /* item places tried for a slot */
#define KIND_PLAIN 0x19     /* the slot kind that is placed last */
#define KIND_FIRST 0x17     /* the two slot kinds placed in the 5th pass */
#define KIND_SECOND 0x18

/*
 * @00033e10: after the battle map is loaded, give the item slots of
 * key_slots their place. Pass 1 records the ground level of each slot
 * and ties a slot to the slot of the item that it holds (ammo_1 to ammo_3 of
 * the item kind). The next passes hand the free slots to the entries of
 * entries: first the items that must be carried by someone, then the
 * rest, then by kind in turn, trying the places in kinds[] until
 * find_list_record accepts one.
 *
 * Some variables do two jobs: `match` is the kind looked for in pass 1 and
 * then tells whether a slot was found; `start` counts the slots in pass 1
 * and is the entry where a round began in the passes by kind.
 */
void hand_out_item_slots(void)
{
    short first;
    short later;
    struct battle_item_kind *item;
    struct entry14 *entry;
    short holder;
    short result;
    struct key_slot *slot;
    short start;
    short kind;
    short match;
    short done = 0;
    short place;
    struct battle_unit *unit;
    short i;
    struct key_slot *other;
    short kinds[KINDS] = { 9, 4, 5, 6, 7, 8 };
    short j;
    short placed;
    short cur;

    slot = key_slots;
    for (holder = 0; holder < SLOTS; holder++, slot++) {
        slot->field_09[2] = cell_ground_level(slot->cell[0],
                slot->cell[1], slot->cell[2]);
        if (slot->is_marked) {
            item = &item_kinds[slot->kind];
            if (item->is_gun != 0 && item->table_index == -1) {
                for (j = 0; j < 3; j++) {
                    other = key_slots;
                    if (j == 0) {
                        match = item->ammo_1;
                    }
                    if (j == 1) {
                        match = item->ammo_2;
                    }
                    if (j == 2) {
                        match = item->ammo_3;
                    }
                    for (start = 0; start < SLOTS; start++, other++) {
                        if (other->is_marked && other->key == -1
                                && other->kind == match) {
                            other->key = holder;
                            /* GOTO: leave both loops */
                            goto next_slot;
                        }
                    }
                }
            }
        }
        next_slot:
        ;
    }
    for (cur = 0, entry = entries; cur < ENTRIES; cur++, entry++) {
        if (entry->is_active && !entry->in_group && entry->side == 0) {
            unit = entry->source;
            for (i = 0, slot = key_slots; i < SLOTS; i++, slot++) {
                if (slot->is_marked && slot->entry_index == NO_OWNER) {
                    item = &item_kinds[slot->kind];
                    if (item->is_gun != 0 && item->is_two_handed != 0) {
                        match = 0;
                        if (item->table_index == -1) {
                            for (j = 0, other = key_slots; j < SLOTS;
                            j++, other++) {
                                if (other->is_marked && other->key == i) {
                                    match = 1;
                                    break;
                                }
                            }
                            if (match == 0) {
                                continue;
                            }
                        }
                        slot->hand = find_list_record(2, cur, slot->kind);
                        slot->entry_index = cur;
                        unit->right_hand = slot->kind;
                        break;
                    }
                }
            }
            if (i == SLOTS) {
                for (i = 0, slot = key_slots; i < SLOTS; i++, slot++) {
                    if (slot->is_marked && slot->entry_index == NO_OWNER) {
                        item = &item_kinds[slot->kind];
                        if (item->is_gun != 0 && item->is_two_handed == 0) {
                            match = 0;
                            if (item->table_index == -1) {
                                for (j = 0, other = key_slots; j < SLOTS;
                                j++, other++) {
                                    if (other->kind != -1
                                            && other->key == i) {
                                        match = 1;
                                        break;
                                    }
                                }
                                if (match == 0) {
                                    continue;
                                }
                            }
                            slot->hand = find_list_record(2, cur,
                                    slot->kind);
                            slot->entry_index = cur;
                            unit->right_hand = slot->kind;
                            break;
                        }
                    }
                }
            }
        }
    }
    slot = key_slots;
    cur = -1;
    for (first = 0; first < SLOTS; first++, slot++) {
        if (slot->is_marked && slot->entry_index == NO_OWNER
                && slot->key == -1) {
            item = &item_kinds[slot->kind];
            if (item->is_ammo != 0) {
                kind = slot->kind;
                if (find_next_matching_entry(cur, slot->kind) != -1) {
                    other = slot;
                    later = first;
                    if (first < SLOTS) {
                        do {
                            if (other->kind == kind
                                    && other->entry_index == NO_OWNER
                                    && other->key == -1 && other->is_marked) {
                                cur = find_next_matching_entry(cur, kind);
                                j = 0;
                                do {
                                    result = find_list_record(kinds[j], cur,
                                            other->kind);
                                    j++;
                                } while (result == -1 && j < KINDS);
                                if (result != -1) {
                                    other->hand = result;
                                    other->entry_index = cur;
                                }
                            }
                            later++;
                            other++;
                        } while (later < SLOTS);
                    }
                }
            }
        }
    }
    slot = key_slots;
    cur = -1;
    for (i = 0; i < SLOTS; i++, slot++) {
        if (slot->is_marked && slot->entry_index == NO_OWNER
                && item_kinds[slot->kind].trigger_mode != 0) {
            start = cur;
            if (start == ENTRIES) {
                start = 0;
            }
            do {
                cur++;
                if (cur == ENTRIES) {
                    cur = 0;
                    if (start == -1) {
                        done = 1;
                        break;
                    }
                }
                entry = &entries[cur];
            } while (start != cur && !(entry->is_active && entry->side == 0
                    && !entry->in_group));
            if (done != 0) {
                break;
            }
            j = 0;
            do {
                result = find_list_record(kinds[j], cur, slot->kind);
                j++;
            } while (result == -1 && j < KINDS);
            if (result != -1) {
                slot->hand = result;
                slot->entry_index = cur;
            }
        }
    }
    slot = key_slots;
    cur = -1;
    for (i = 0; i < SLOTS; i++, slot++) {
        if (slot->is_marked && slot->entry_index == NO_OWNER
                && (slot->kind == KIND_FIRST
                || slot->kind == KIND_SECOND)) {
            start = cur;
            if (start == ENTRIES) {
                start = 0;
            }
            do {
                cur++;
                if (cur == ENTRIES) {
                    cur = 0;
                    if (start == -1) {
                        done = 1;
                        break;
                    }
                }
                entry = &entries[cur];
            } while (start != cur && !(entry->is_active && entry->side == 0
                    && !entry->in_group));
            if (done != 0) {
                break;
            }
            place = 0;
            do {
                result = find_list_record(kinds[place], cur, slot->kind);
                place++;
            } while (result == -1 && place < KINDS);
            if (result != -1) {
                slot->hand = result;
                slot->entry_index = cur;
            }
        }
    }
    slot = key_slots;
    cur = 0;
    entry = entries;
    for (i = 0; i < SLOTS; i++, slot++) {
        if (cur == ENTRIES) {
            break;
        }
        if (slot->is_marked && slot->entry_index == NO_OWNER
                && slot->kind == KIND_PLAIN) {
            placed = 0;
            if (cur < ENTRIES) {
                do {
                    if (placed != 0) {
                        break;
                    }
                    if (entry->is_active && entry->side == 0
                            && !entry->in_group
                            && entry->source->psi_skill != 0) {
                        j = 0;
                        do {
                            result = find_list_record(kinds[j], cur,
                                    slot->kind);
                            j++;
                        } while (result == -1 && j < KINDS);
                        if (result != -1) {
                            slot->hand = result;
                            slot->entry_index = cur;
                            placed = 1;
                        }
                    }
                    cur++;
                    entry++;
                } while (cur < ENTRIES);
            }
        }
    }
}

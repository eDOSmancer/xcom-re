#include "game.h"

#define SLOT_COUNT 170
#define CARRY_LIMIT 25     /* grid cells that a unit's items may cover */
#define MIN_SCORE 5

/*
 * @00018f00: is the item in key slot `slot_no` worth a walk for the current
 * unit? Without a nearest entry the score starts at the kind's pickup_value. It
 * drops to 0 for a weapon (is_gun) that is neither loaded nor has its
 * ammunition carried by the unit, for ammunition (is_ammo) that fits nothing
 * the unit carries, and for an item too large for the cells the unit has left.
 * With a nearest entry the score is 0. The distance to the slot is taken off;
 * returns 1 when more than MIN_SCORE is left.
 * That CARRY_LIMIT counts grid cells is inferred from span_x * span_y.
 */
short worth_a_walk(short slot_no)
{
    struct key_slot *slot;
    struct battle_item_kind *kind;
    struct battle_item_kind *other;
    struct key_slot *link;
    short found;
    short room;
    short i;
    short score;
    short result;

    slot = &key_slots[slot_no];
    kind = &item_kinds[slot->kind];
    result = 0;
    score = 0;
    if (nearest_entry == NULL) {
        score = kind->pickup_value;
        if (kind->is_gun != 0) {
            found = 0;
            if (kind->table_index == -1) {
                link = key_slots;
                for (i = 0; i < SLOT_COUNT; i++, link++) {
                    if (link->kind != -1 && link->key == slot_no
                        && link->rounds_or_fuse != 0) {
                        found = 1;
                        break;
                    }
                }
                if (found == 0) {
                    link = key_slots;
                    for (i = 0; i < SLOT_COUNT; i++, link++) {
                        if (link->entry_index == current_index
                            && (link->kind == kind->ammo_1
                                || link->kind == kind->ammo_2
                                || link->kind == kind->ammo_3)) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (found == 0) {
                    score = 0;
                }
            }
        }
        if (kind->is_ammo != 0) {
            found = 0;
            link = key_slots;
            for (i = 0; i < SLOT_COUNT; i++, link++) {
                if (link->kind != -1 && link->entry_index == current_index) {
                    other = &item_kinds[link->kind];
                    if (slot->kind == other->ammo_1
                        || slot->kind == other->ammo_2
                        || slot->kind == other->ammo_3) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found == 0) {
                score = 0;
            }
        }
        if (score != 0) {
            room = CARRY_LIMIT;
            link = key_slots;
            for (i = 0; i < SLOT_COUNT; i++, link++) {
                if (link->kind != -1 && link->entry_index == current_index) {
                    other = &item_kinds[link->kind];
                    room -= other->span_x * other->span_y;
                }
            }
            if (room < kind->span_x * kind->span_y) {
                score = 0;
            }
        }
    }
    score -= setup_line_and_sum(current_x, current_y,
                                slot->cell[1], slot->cell[0]);
    if (score > MIN_SCORE) {
        result = 1;
    }
    return result;
}

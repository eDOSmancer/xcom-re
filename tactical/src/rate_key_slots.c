#include "game.h"

#define KEY_SLOT_COUNT 170

/*
 * @00018b70: rate every key slot of the current entry and return the index
 * of the best one, or -1. The rating starts from a base value taken from
 * the slot's item kind (or, for a kind that has none of its own, from a
 * linked slot of another kind), is scaled down by the unit's remaining
 * time units, by the slot's flags, and by kind_percent for the unit that
 * nearest_entry stands for, and finally gets a bonus that falls with the
 * distance from the origin to nearest_x/nearest_y.
 */
short rate_key_slots(void)
{
    short by_kind;
    short best = -1;
    short j;
    short i;
    short best_score = 0;
    short kind_index;
    short distance;
    struct key_slot *link;
    short score;
    struct key_slot *slot;
    short pct;
    struct battle_item_kind *kind;
    struct battle_item_kind *link_kind;

    slot = key_slots;
    for (i = 0; i < KEY_SLOT_COUNT; i++, slot++) {
        if (slot->kind == -1 || slot->entry_index != current_index) {
            continue;
        }
        kind = &item_kinds[slot->kind];
        if (kind->is_weapon == 0) {
            continue;
        }
        by_kind = 0;
        score = by_kind;
        if (kind->is_gun != 0) {
            if (kind->table_index != -1) {
                kind_index = kind->table_index;
                score = kind->damage;
                link = NULL;
            } else {
                /* A slot of another kind that points back at this one. */
                link = key_slots;
                for (j = 0; j < KEY_SLOT_COUNT; j++, link++) {
                    if (link->kind != -1 && link->key == i
                            && link->rounds_or_fuse != 0) {
                        link_kind = &item_kinds[link->kind];
                        score = link_kind->damage;
                        kind_index = link_kind->table_index;
                        break;
                    }
                }
                if (score == 0) {
                    /* Or one that this kind names (fields 1a to 1c). */
                    link = key_slots;
                    for (j = 0; j < KEY_SLOT_COUNT; j++, link++) {
                        if (link->entry_index == current_index
                                && link->kind != -1
                                && (kind->ammo_1 == (short)link->kind
                                    || kind->ammo_2 == (short)link->kind
                                    || kind->ammo_3 == (short)link->kind)
                                && link->rounds_or_fuse != 0) {
                            link_kind = &item_kinds[link->kind];
                            by_kind = 1;
                            score = link_kind->damage;
                            kind_index = link_kind->table_index;
                            break;
                        }
                    }
                }
            }
        } else if (kind->field_2f != 0) {
            score = kind->rounds;
            kind_index = kind->attack_kind;
            link = NULL;
        }
        if (score != 0) {
            if (slot->hand != 0) {
                if (current_unit->time_units <= 3) {
                    score = 0;
                } else {
                    score = score * (current_unit->time_units - 3)
                            / current_unit->time_units;
                }
            }
            if (by_kind != 0) {
                if (current_unit->time_units <= 15) {
                    score = 0;
                } else {
                    score = score * (current_unit->time_units - 15)
                            / current_unit->time_units;
                }
            }
            if (link != NULL && link->rounds_or_fuse < 5) {
                score = score * 80 / 100;
            }
            if (nearest_entry != NULL) {
                pct = kind_percent[kind_index]
                                  [nearest_entry->source->armour_kind];
                score = score * pct / 100;
                distance = setup_line_and_sum(current_x, current_y,
                                              nearest_x, nearest_y)
                           + 1;
                if (kind->is_gun != 0) {
                    score += kind->aimed_accuracy * distance / 100;
                    score += kind->snap_cost / distance;
                } else if (current_unit->max_time_units / 3 + distance * 2
                           < current_unit->time_units) {
                    score += kind->strike_accuracy / (distance * 10);
                    score += kind->field_29 / (distance * 10);
                } else {
                    score = 0;
                }
            }
        }
        if (score > best_score) {
            best_score = score;
            best = i;
        }
    }
    return best;
}

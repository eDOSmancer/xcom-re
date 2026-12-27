#include "game.h"

#define NO_ATTACK_KIND 9
#define NO_ITEM 0xff
#define SLOT_COUNT 170
#define PERCENT 100
#define FIRST_LOCKED_KIND 0x22
#define LAST_LOCKED_KIND 0x31

/*
 * @00025de0: whether the unit can attack now. A unit with a weapon of its own
 * (attack_index) needs the time units for the second kind of shot of that
 * weapon. Any other needs a weapon in one of its two hands (hand is 0 or
 * 1) that is loaded and leaves it time enough to use it. Side 0 can use item
 * kinds 0x22 to 0x31 only when item_known is set for them. A unit of kind 9
 * with a weapon of its own never can; why is not known. Returns 1 or 0.
 */
short can_unit_attack(short unit)
{
    struct entry14 *entry;
    short result = 0;
    struct battle_unit *stats;
    struct key_slot *other;
    struct battle_item_kind *item;
    short loaded;
    struct key_slot *slot;
    short k;
    short j;

    entry = &entries[unit];
    stats = entry->source;
    slot = key_slots;
    if (stats->attack_index != NO_ITEM) {
        if (stats->shots_left != 0 && stats->unit_kind != NO_ATTACK_KIND) {
            if (unit_attacks[stats->attack_index].snap_cost != 0
                && stats->time_units
                >= unit_attacks[stats->attack_index].snap_cost
                * stats->max_time_units / PERCENT) {
                result = 1;
            }
        }
    } else {
        for (k = 0; k < SLOT_COUNT; k++, slot++) {
            if (slot->kind != -1 && slot->entry_index == unit) {
                if ((slot->hand == 0 || slot->hand == 1)
                    && (entry->side != 0 || slot->kind < FIRST_LOCKED_KIND
                        || slot->kind > LAST_LOCKED_KIND
                        || mission_state.item_known[slot->kind - 0x22] != 0)) {
                    item = &item_kinds[slot->kind];
                    if (item->is_weapon != 0) {
                        loaded = 0;
                        if (item->table_index == -1) {
                            other = key_slots;
                            for (j = 0; j < SLOT_COUNT; j++, other++) {
                                if (other->kind != -1 && k == other->key
                                    && other->rounds_or_fuse != 0) {
                                    loaded = 1;
                                }
                            }
                            if (loaded == 0) {
                                continue;
                            }
                        }
                        if (item->snap_cost != 0
                            && stats->time_units
                            >= item->snap_cost * stats->max_time_units
                            / PERCENT) {
                            result = 1;
                            break;
                        }
                    }
                }
            }
        }
    }
    return result;
}

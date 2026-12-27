#include "game.h"

#define ENTRY_COUNT 80
#define MARK_COUNT 400
#define SLOT_COUNT 80
#define PERCENT 100
#define RAISE_PERCENT 40
#define BLAST_KIND 1      /* blast_kind of a mark: damage to the unit itself */
#define STUN_KIND 2       /* blast_kind of a mark: stun, and from 3 up */
#define BLAST_UP 3        /* kinds from here on stun like kind 2, but more */
#define NO_SLOT (-1)

/*
 * @000444c0: applies the damage of the cell marks to the units. First every
 * unit entry whose unit has damage_turns set rolls a percentage of the kind's
 * limit (armour_roll_limit) off health and is told so (turn_entry_into_slots)
 * when that is not enough, then counts damage_turns down. Then for every mark
 * in use, the entries and key slots at the mark's cell get the effect of the
 * mark by its kind: kind 1 takes count_03 off health (a unit with nothing left
 * drops to 0 and is reported by turn_entry_into_slots; a slot of the kind with
 * a low enough limit is freed), kind 2 and above add to stun, and when that
 * goes above health drop_entry_as_item is called.
 */
void apply_mark_damage_to_units(void)
{
    struct cell_mark *mark = cell_marks;
    short limit;
    struct entry14 *entry = entries;
    struct key_slot *slot;
    struct battle_unit *unit;
    short m;
    short hit;
    short s;
    short i;
    signed char x;
    signed char y;
    signed char z;

    for (i = 0; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active && (!entry->in_group || entry->part == 0)) {
            unit = entry->source;
            if (unit->damage_turns != 0) {
                limit = armour_roll_limit[unit->armour_kind];
                if (limit != 0) {
                    hit = random_upto(5) + 5;
                    hit = hit * limit / PERCENT;
                    if (unit->health > hit) {
                        unit->health -= hit;
                        if (unit->stun >= unit->health) {
                            turn_entry_into_slots(i);
                        }
                    } else {
                        turn_entry_into_slots(i);
                    }
                }
                unit->damage_turns--;
            }
        }
    }
    for (m = 0; m < MARK_COUNT; m++, mark++) {
        if (mark->blast_kind == 0) {
            continue;
        }
        y = mark->y_00;
        x = mark->x_01;
        z = mark->z_02;
        entry = entries;
        for (i = 0; i < ENTRY_COUNT; i++, entry++) {
            if (entry->is_active && (!entry->in_group || entry->part == 0)
                && entry->y == y && entry->x == x
                && entry->level == z) {
                unit = entry->source;
                if (mark->blast_kind == BLAST_KIND) {
                    if (unit->health > mark->count_03) {
                        limit = armour_roll_limit[unit->armour_kind];
                        if (limit != 0) {
                            hit = mark->count_03;
                            hit = hit * limit / PERCENT;
                            unit->health -= hit;
                            if ((unsigned short)random_upto(PERCENT)
                                < 40 * limit / PERCENT) {
                                raise_unit_field_72(i);
                            }
                        }
                    } else {
                        unit->health = 0;
                        turn_entry_into_slots(i);
                    }
                }
                if (mark->blast_kind == STUN_KIND && entry->side != 1
                    && !unit->bit_7 && unit->has_turret == 0) {
                    unit->stun += mark->count_03 / 4 + 1;
                    if (unit->stun > unit->health) {
                        drop_entry_as_item(i);
                    }
                }
                if (mark->blast_kind >= BLAST_UP && !unit->bit_7
                    && unit->has_turret == 0) {
                    unit->stun += mark->count_03 / 2 + 1;
                    if (unit->stun > unit->health) {
                        drop_entry_as_item(i);
                    }
                }
            }
        }
        slot = key_slots;
        for (s = 0; s < SLOT_COUNT; s++, slot++) {
            if (slot->kind != NO_SLOT && slot->cell[0] == y
                && slot->cell[1] == x && slot->cell[2] == z) {
                if (slot->bit_3) {
                    entry = &entries[slot->rounds_or_fuse];
                    unit = entry->source;
                    if (mark->blast_kind == BLAST_KIND) {
                        if (unit->health > mark->count_03) {
                            unit->health -= mark->count_03;
                        } else {
                            unit->health = 0;
                            turn_entry_into_slots(i);
                        }
                    }
                    if (mark->blast_kind == STUN_KIND && entry->side != 1
                        && !unit->bit_7 && unit->has_turret == 0) {
                        unit->stun += mark->count_03 / 4 + 1;
                    }
                    if (mark->blast_kind >= BLAST_UP && !unit->bit_7
                        && unit->has_turret == 0) {
                        unit->stun += mark->count_03 / 2 + 1;
                    }
                } else if (mark->blast_kind == BLAST_KIND) {
                    if (mark->count_03
                        >= item_kinds[slot->kind].break_damage) {
                        slot->kind = NO_SLOT;
                    }
                }
            }
        }
    }
}

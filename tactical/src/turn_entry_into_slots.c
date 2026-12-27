#include "game.h"

#define GROUP_LEN       4       /* entries handled together */
#define KEY_SLOTS       170     /* slots of key_slots */
#define SFX_VOLUME      63
#define SFX_PAN         160
#define SFX_STOP        32

/*
 * @000243e0: take the entry at index off the map (all four of its group when
 * in_group is set) and leave things there instead. Its side is toggled when
 * bit_6 is set. The key slots that it held are put on its cell, and each of
 * its cells gets a new slot whose kind counts up from unk_26[0] of the unit.
 * At the end the counters for that side are raised. When sounds_off is set
 * there is no sound and most counters stay as they are.
 */
void turn_entry_into_slots(short index)
{
    short x;
    struct key_slot *slot;
    short n;
    short k;
    short y;
    short mark;
    short base;
    struct battle_unit *unit;
    short count;
    short sound;
    short volume;
    short j;
    short i;
    struct entry14 *e;

    e = &entries[index];
    unit = e->source;
    slot = key_slots;
    mark = e->taken_over;
    no_op(14);
    if (sounds_off == 0) {
        sound = unit_kind_sound[unit->unit_kind];
        if (unit->unit_kind < KIND_TANK && unit->is_female != 0) {
            sound = 50;
        }
        play_sound(sound, SFX_VOLUME, SFX_PAN);
    } else {
        mark = 0;
    }
    volume = 100;
    if (e->side == 0) {
        if (unit->rank == 5) {
            volume = 175;
        }
        if (unit->rank == 4) {
            volume = 150;
        }
        if (unit->rank == 3) {
            volume = 130;
        }
        if (unit->rank == 2) {
            volume = 120;
        }
    }
    if (unit->unk_47[0] != 0) {
        DAT_000922ee = 1;
    }
    if (e->in_group != 0) {
        count = e->part;
        n = GROUP_LEN;
        e -= count;
        index -= count;
        e[0].is_active = 0;
        e[1].is_active = 0;
        e[2].is_active = 0;
        e[3].is_active = 0;
        if (e->bit_6 != 0) {
            if (e->side != 0) {
                e[0].side = 0;
                e[1].side = 0;
                e[2].side = 0;
                e[3].side = 0;
            } else {
                e[0].side = 1;
                e[1].side = 1;
                e[2].side = 1;
                e[3].side = 1;
            }
        }
        update_side_levels((short)e->side, volume);
        for (i = 0; i < KEY_SLOTS; i++, slot++) {
            if (slot->kind != -1 && slot->entry_index == index) {
                slot->entry_index = -1;
                slot->cell[0] = e->y;
                slot->cell[1] = e->x;
                slot->cell[2] = e->level;
                slot->field_09[2] = cell_ground_level(slot->cell[0],
                                                      slot->cell[1],
                                                      slot->cell[2]);
            }
        }
    } else {
        n = 1;
        e->is_active = 0;
        if (e->bit_6 != 0) {
            if (e->side != 0) {
                e->side = 0;
            } else {
                e->side = 1;
            }
        }
        update_side_levels((short)e->side, volume);
        for (j = 0; j < KEY_SLOTS; j++, slot++) {
            if (slot->kind != -1 && slot->entry_index == index) {
                slot->entry_index = -1;
                slot->cell[0] = e->y;
                slot->cell[1] = e->x;
                slot->cell[2] = e->level;
                slot->field_09[2] = cell_ground_level(slot->cell[0],
                                                      slot->cell[1],
                                                      slot->cell[2]);
            }
        }
    }
    y = e->y;
    x = e->x;
    /* a large unit: the first row, then the second one from its left end */
    for (k = 0, base = unit->unk_26[0]; k < n; k++) {
        i = find_free_key_slot();
        if ((e->side == 0 || e->side == 2)
            && current_unit->unit_kind == KIND_CHRYSSALID) {
            i = -1;
        }
        if (i != -1) {
            slot = key_slots + i;
            slot->kind = base;
            slot->cell[0] = y;
            slot->cell[1] = x;
            slot->cell[2] = e->level;
            slot->is_marked = mark;
            slot->is_flagged = mark;
            slot->entry_index = -1;
            if (sounds_off == 0) {
                if (active_side == 0) {
                    slot->is_marked = 1;
                } else {
                    slot->is_flagged = 1;
                }
            }
            slot->rounds_or_fuse = index;
            slot->key = -1;
            slot->is_shown = 0;
            slot->field_09[0] = unit->unit_kind;
            slot->field_09[1] = unit->rank;
            slot->bit_3 = 0;
            update_column_level(slot->cell[0], slot->cell[1],
                         slot->cell[2]);
            slot->field_09[2] = cell_ground_level(slot->cell[0],
                                                  slot->cell[1],
                                                  slot->cell[2]);
        }
        if (k == 1) {
            x--;
            y++;
        } else {
            x++;
        }
        base++;
    }
    if (e->side == 1) {
        if (sounds_off == 0) {
            lost_side1_count++;
            lost_side1_points += (unsigned char)unit->unk_26[1];
            if (current_entry->side == 0) {
                current_unit->kills++;
            }
        }
    } else if (e->side == 0) {
        if (e->in_group != 0) {
            lost_side0_group_count++;
            lost_side0_group_points -= (unsigned char)unit->unk_26[1];
        } else {
            lost_side0_count++;
            lost_side0_points -= (unsigned char)unit->unk_26[1];
        }
    } else if (sounds_off == 0) {
        if (current_entry->side == 0) {
            DAT_00073a8a++;
        } else {
            others_lost_count++;
        }
    }
    if (sounds_off == 0) {
        StopFx(SFX_STOP);
    }
    no_op(15);
}

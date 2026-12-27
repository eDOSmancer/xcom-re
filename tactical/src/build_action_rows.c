#include "game.h"

#define NOT_SET 0xff
#define PERCENT 100
#define NO_ACCURACY -1

/* Kinds of action, for the rows that prove what they are. */
#define THROW 0
#define AUTO_SHOT 1
#define SNAP_SHOT 2
#define AIMED_SHOT 3
#define LAUNCH 10
#define SLOT_COUNT 170

/*
 * @00034c30: builds the list of actions that the current unit can take with
 * the item in its hand (mode 1 is the right hand, 0 the left): action_count
 * rows with the kind of action, the accuracy (-1 for none), the cost in time
 * units, the damage and the kind of damage. A unit with a row in
 * unit_attacks fights with that instead. On the way current_key_slot becomes
 * the slot of the item and ammo_slot the slot of its ammunition.
 */
void build_action_rows(short mode)
{
    short j;
    short damage_kind;
    short accuracy;
    short cost;
    struct battle_item_kind *kind;
    unsigned char item;
    short scale;
    short score;
    short i;
    short value;     /* used for several things */
    struct key_slot *slot;
    short slot_no = -1;
    unsigned char *places;
    short power;

    value = current_unit->torso_part;
    places = slot_rows[value];
    slot = key_slots;
    action_count = 0;
    current_unit->bit_5 = mode;
    if (mode != 0) {
        item = current_unit->right_hand;
    } else {
        item = current_unit->left_hand;
    }
    calc_unit_modifiers();
    if (current_unit->attack_index != NOT_SET) {
        slot_no = current_unit->attack_index;
    }
    if (item == NOT_SET && slot_no == -1) {
        return;
    }
    if (slot_no == -1) {
        current_key_slot = NULL;
        for (i = 0; i < SLOT_COUNT; i++, slot++) {
            if (slot->kind != -1 && slot->entry_index == current_index
                    && slot->key == -1
                    && (places[slot->hand * 4 + 2] == 3 - mode
                    || current_unit->has_turret != 0)) {
                current_key_slot = slot;
                DAT_0008d2ec = slot;
                break;
            }
        }
        ammo_slot = NULL;
        slot = key_slots;
        for (j = 0; j < SLOT_COUNT; j++, slot++) {
            if (slot->kind != -1 && slot->key == i) {
                ammo_slot = slot;
                break;
            }
        }
        kind = &item_kinds[current_key_slot->kind];
    }
    if (current_unit->has_turret == 0 && slot_no == -1) {
        action_rows[action_count][0] = THROW;
        action_rows[action_count][1] = current_unit->turn_offset;
        action_rows[action_count][2] = current_unit->max_time_units / 4;
        action_count++;
    }
    if (slot_no != -1) {
        accuracy = current_unit->health * 25 / current_unit->max_health + 75;
        scale = current_unit->base_accuracy;
        scale = scale * accuracy / PERCENT;
        if (unit_attacks[slot_no].launch_only != 0) {
            action_rows[action_count][0] = LAUNCH;
            action_rows[action_count][1] = NO_ACCURACY;
            action_rows[action_count][2] =
                    current_unit->max_time_units * 2 / 3;
            action_rows[action_count][3] = unit_attacks[slot_no].damage;
            action_rows[action_count][4] = unit_attacks[slot_no].table_index;
            action_count++;
        } else {
            if (unit_attacks[slot_no].snap_accuracy != 0) {
                accuracy = scale * unit_attacks[slot_no].snap_accuracy;
                accuracy = accuracy / PERCENT;
                power = current_unit->max_time_units
                        * unit_attacks[slot_no].snap_cost;
                power = power / PERCENT;
                action_rows[action_count][0] = SNAP_SHOT;
                action_rows[action_count][1] = accuracy;
                action_rows[action_count][2] = power;
                action_rows[action_count][3] = unit_attacks[slot_no].damage;
                action_rows[action_count][4] =
                        unit_attacks[slot_no].table_index;
                action_count++;
            }
            if (unit_attacks[slot_no].auto_accuracy != 0) {
                value = unit_attacks[slot_no].auto_accuracy * scale;
                value = value / PERCENT;
                cost = current_unit->max_time_units
                        * unit_attacks[slot_no].auto_cost;
                cost = cost / PERCENT;
                action_rows[action_count][0] = AUTO_SHOT;
                action_rows[action_count][1] = value;
                action_rows[action_count][2] = cost;
                action_rows[action_count][3] = unit_attacks[slot_no].damage;
                action_rows[action_count][4] =
                        unit_attacks[slot_no].table_index;
                action_count++;
            }
            if (unit_attacks[slot_no].aimed_accuracy != 0) {
                accuracy = scale * unit_attacks[slot_no].aimed_accuracy;
                accuracy = accuracy / PERCENT;
                cost = current_unit->max_time_units
                        * unit_attacks[slot_no].aimed_cost;
                cost = cost / PERCENT;
                action_rows[action_count][0] = AIMED_SHOT;
                action_rows[action_count][1] = accuracy;
                action_rows[action_count][2] = cost;
                action_rows[action_count][3] = unit_attacks[slot_no].damage;
                action_rows[action_count][4] =
                        unit_attacks[slot_no].table_index;
                action_count++;
            }
        }
        return;
    }
    if (kind->trigger_mode != 0 && current_key_slot->rounds_or_fuse == 0) {
        action_rows[action_count][0] = 7;
        action_rows[action_count][1] = NO_ACCURACY;
        action_rows[action_count][2] = current_unit->max_time_units / 2;
        action_count++;
    }
    if (kind->field_33 != 0 && ammo_slot != NULL
            && ammo_slot->rounds_or_fuse != 0) {
        action_rows[action_count][0] = LAUNCH;
        action_rows[action_count][1] = NO_ACCURACY;
        action_rows[action_count][2] = current_unit->max_time_units * 2 / 3;
        action_rows[action_count][3] = item_kinds[ammo_slot->kind].damage;
        action_rows[action_count][4] =
                item_kinds[ammo_slot->kind].table_index;
        action_count++;
    }
    if (item == 0x17) {
        action_rows[action_count][0] = 8;
        action_rows[action_count][1] = NO_ACCURACY;
        action_rows[action_count][2] = current_unit->max_time_units / 4;
        action_count++;
    }
    if (item == 0x18) {
        action_rows[action_count][0] = 9;
        action_rows[action_count][1] = NO_ACCURACY;
        action_rows[action_count][2] = 10;
        action_count++;
    }
    if (item == 0x19 && current_unit->psi_skill != 0) {
        action_rows[action_count][0] = 11;
        action_rows[action_count][1] = NO_ACCURACY;
        action_rows[action_count][2] = 25;
        action_count++;
        action_rows[action_count][0] = 12;
        action_rows[action_count][1] = NO_ACCURACY;
        action_rows[action_count][2] = 25;
        action_count++;
    }
    if (item == 0x2e) {
        action_rows[action_count][0] = 13;
        action_rows[action_count][1] = NO_ACCURACY;
        action_rows[action_count][2] = current_unit->max_time_units / 2;
        action_count++;
    }
    if (kind->is_weapon != 0 && kind->field_33 == 0) {
        score = unit_accuracy(current_unit, kind, mode);
        damage_kind = power = 0;
        if (kind->table_index == -1) {
            if (ammo_slot != NULL) {
                power = item_kinds[ammo_slot->kind].damage;
                damage_kind = item_kinds[ammo_slot->kind].table_index;
            }
        } else {
            power = kind->damage;
            damage_kind = kind->table_index;
        }
        if (kind->auto_cost != 0) {
            accuracy = score * kind->auto_accuracy;
            accuracy = accuracy / PERCENT;
            cost = current_unit->max_time_units * kind->auto_cost;
            cost = cost / PERCENT;
            action_rows[action_count][0] = AUTO_SHOT;
            action_rows[action_count][1] = accuracy;
            action_rows[action_count][2] = cost;
            action_rows[action_count][3] = power;
            action_rows[action_count][4] = damage_kind;
            action_count++;
        }
        if (kind->snap_cost != 0) {
            accuracy = score * kind->snap_accuracy;
            accuracy = accuracy / PERCENT;
            cost = current_unit->max_time_units * kind->snap_cost;
            cost = cost / PERCENT;
            action_rows[action_count][0] = SNAP_SHOT;
            action_rows[action_count][1] = accuracy;
            action_rows[action_count][2] = cost;
            action_rows[action_count][3] = power;
            action_rows[action_count][4] = damage_kind;
            action_count++;
        }
        if (kind->aimed_cost != 0) {
            accuracy = score * kind->aimed_accuracy;
            accuracy = accuracy / PERCENT;
            cost = current_unit->max_time_units * kind->aimed_cost;
            cost = cost / PERCENT;
            action_rows[action_count][0] = AIMED_SHOT;
            action_rows[action_count][1] = accuracy;
            action_rows[action_count][2] = cost;
            action_rows[action_count][3] = power;
            action_rows[action_count][4] = damage_kind;
            action_count++;
        }
    }
    if (item == 0x1a) {
        value = current_unit->max_time_units * kind->field_29;
        value = value / PERCENT;
        action_rows[action_count][0] = 6;
        action_rows[action_count][1] = 100;
        action_rows[action_count][2] = value;
        action_rows[action_count][3] = kind->rounds;
        action_rows[action_count][4] = kind->attack_kind;
        action_count++;
    }
}

#include "game.h"

#define NO_VALUE 0xff
#define SLOT_COUNT 170
#define NO_TABLE (-1)

/*
 * @00026080: the unit of entry `index` attacks the current place. A unit with
 * an attack of its own (attack_index) uses that; otherwise the key slots of
 * the entry are searched for a weapon the unit can pay for, with ammunition
 * if it needs any. The weapon in the hand that bit_5 names is taken; if there
 * is none, the last one found. Then the shot is traced and its effect played.
 * Returns 1 when the place was in reach. The weapon search relies on
 * can_unit_attack: were no weapon found, best_slot and best_weapon would be
 * used without a value.
 */
short start_unit_attack(short index)
{
    short result;
    short done;
    short best_accuracy;
    short time_units;
    short facing;
    short attack;
    short slot_no;
    short item_kind;
    short health;
    short j;
    short saved_y;
    short saved_x;
    short saved_z;
    struct entry14 *entry;
    struct battle_unit *unit;
    struct key_slot *slot;
    struct key_slot *ammo;
    struct key_slot *best_slot;
    struct key_slot *best_ammo;
    struct battle_item_kind *item;
    struct battle_item_kind *weapon;
    struct battle_item_kind *best_weapon;
    struct battle_unit *saved_unit;
    struct entry14 *saved_entry;

    result = 0;
    done = 0;
    best_accuracy = 0;
    no_op(6);
    entry = &entries[index];
    unit = entry->source;
    time_units = unit->time_units;
    facing = offset_direction(entry->y, entry->x, current_y, current_x);
    if (unit->has_turret != 0) {
        turn_unit_to(entry, facing);
    } else {
        turn_unit_toward(entry, facing);
    }
    unit->time_units = time_units;
    set_screen_position(entry);
    if (probe_entry_at_cell(current_y, current_x, current_z) != 0) {
        result = 1;
        if (unit->attack_index != NO_VALUE) {
            attack = unit->attack_index;
            item_kind = unit_attacks[attack].item;
            mark_set_index = shot_params[item_kind][0];
            shot_sound = shot_params[item_kind][1];
            impact_sound = shot_params[item_kind][2];
            focus_box_size = shot_params[item_kind][3];
            attack_table_kind = unit_attacks[attack].table_index;
            attack_damage = unit_attacks[attack].damage;
            unit->time_units -= unit->max_time_units
                * unit_attacks[unit->attack_index].snap_cost / 100;
            shot_accuracy = unit->base_accuracy;
            health = unit->health * 25 / unit->max_health + 75;
            shot_accuracy = shot_accuracy * health / 100;
            shot_accuracy = shot_accuracy * unit_attacks[attack].snap_accuracy
                / 100;
        } else {
            best_ammo = NULL;
            slot = key_slots;
            for (slot_no = 0; slot_no < SLOT_COUNT; slot_no++, slot++) {
                ammo = NULL;
                if (slot->kind != -1 && slot->entry_index == index
                    && (slot->hand == 0 || slot->hand == 1)
                    && slot->key == -1) {
                    item = &item_kinds[slot->kind];
                    if (item->is_weapon != 0
                        && item->snap_cost * unit->max_time_units / 100
                            <= unit->time_units) {
                        if (item->table_index != NO_TABLE) {
                            weapon = item;
                            attack_table_kind = weapon->table_index;
                            attack_damage = weapon->damage;
                            mark_set_index = shot_params[slot->kind][0];
                            shot_sound = shot_params[slot->kind][1];
                            impact_sound = shot_params[slot->kind][2];
                            focus_box_size = shot_params[slot->kind][3];
                            if (slot->hand != 0) {
                                shot_accuracy = unit_accuracy(unit, weapon, 0);
                            } else {
                                shot_accuracy = unit_accuracy(unit, weapon, 1);
                            }
                            shot_accuracy = shot_accuracy
                                * weapon->snap_accuracy / 100;
                            if (slot->hand == unit->bit_5) {
                                best_accuracy = shot_accuracy;
                                best_slot = slot;
                                best_weapon = weapon;
                            } else {
                                done = 1;
                            }
                        } else {
                            ammo = key_slots;
                            for (j = 0; j < SLOT_COUNT; j++, ammo++) {
                                if (ammo->kind != -1 && ammo->key == slot_no
                                    && ammo->rounds_or_fuse != 0) {
                                    weapon = item;
                                    item = &item_kinds[ammo->kind];
                                    attack_damage = item->damage;
                                    mark_set_index =
                                        shot_params[slot->kind][0];
                                    shot_sound = shot_params[slot->kind][1];
                                    impact_sound = shot_params[slot->kind][2];
                                    focus_box_size =
                                        shot_params[slot->kind][3];
                                    attack_table_kind = item->table_index;
                                    if (slot->hand != 0) {
                                        shot_accuracy =
                                            unit_accuracy(unit, weapon, 0);
                                    } else {
                                        shot_accuracy =
                                            unit_accuracy(unit, weapon, 1);
                                    }
                                    shot_accuracy = shot_accuracy
                                        * weapon->snap_accuracy / 100;
                                    if (slot->hand != unit->bit_5) {
                                        done = 1;
                                        break;
                                    }
                                    best_accuracy = shot_accuracy;
                                    best_slot = slot;
                                    best_weapon = weapon;
                                    best_ammo = ammo;
                                }
                            }
                        }
                        if (done != 0) {
                            break;
                        }
                    }
                }
            }
            if (slot_no == SLOT_COUNT) {
                weapon = best_weapon;
                slot = best_slot;
                ammo = best_ammo;
                if (weapon->table_index == NO_TABLE) {
                    item = &item_kinds[ammo->kind];
                } else {
                    item = weapon;
                }
                attack_damage = item->damage;
                attack_table_kind = item->table_index;
                mark_set_index = shot_params[slot->kind][0];
                shot_sound = shot_params[slot->kind][1];
                impact_sound = shot_params[slot->kind][2];
                focus_box_size = shot_params[slot->kind][3];
                if (slot->hand == 0) {
                    unit->bit_5 = 1;
                }
                if (slot->hand == 1) {
                    unit->bit_5 = 0;
                }
                shot_accuracy = best_accuracy;
            }
            unit->time_units -= unit->max_time_units * weapon->snap_cost / 100;
        }
        shot_countdown = fire_speed + 1;
        saved_y = view_y;
        saved_x = view_x;
        saved_z = view_z;
        if (entry->taken_over || (DAT_00073a46 != 0 && entry->side != 2)) {
            entry->taken_over = 1;
            set_origin(entry->y, entry->x, entry->level);
            DAT_00073a56 = 1;
        } else {
            DAT_00073a56 = 0;
        }
        unit->is_raised = 1;
        DAT_00091fe0 = 0;
        DAT_00091fdc = 0;
        mouse_on_map = 0;
        draw_view_window();
        unpack_picture(icons_picture, screen);
        if (active_side == 0) {
            draw_small_number(layer_view_mode, 15, screen + 0xbc68);
            darken_mode_block();
        }
        copy_to_screen(1);
        DAT_00073a1c = 1;
        scatter_end_point();
        saved_unit = current_unit;
        saved_entry = current_entry;
        current_entry = entry;
        current_unit = unit;
        trace_shot_path(1);
        if (hit_unit != 0 || hit_terrain != 0) {
            if (attack_table_kind == 2 || attack_table_kind == 1
                || attack_table_kind == 5) {
                if (hit_terrain != 0 || hit_unit != 0) {
                    if (cursor_tile_type == 1 || cursor_tile_type == 2) {
                        step_cursor_towards_last();
                    }
                    if (attack_table_kind == 2) {
                        play_effect(cursor_x, cursor_y, cursor_z,
                            attack_damage, 2, attack_damage / 20, 0);
                    } else if (attack_table_kind == 5) {
                        play_effect(cursor_x, cursor_y, cursor_z,
                            attack_damage, 2, attack_damage / 20, 6);
                    } else {
                        if (hit_unit != 0) {
                            raise_unit_field_72(marked_index);
                        }
                        play_effect(cursor_x, cursor_y, cursor_z,
                            attack_damage, 2, attack_damage / 40, 5);
                        apply_mark_damage_to_units();
                    }
                }
            } else {
                if (hit_terrain != 0) {
                    damage_cursor_cell();
                }
                if (hit_unit != 0) {
                    apply_damage(attack_side, 1);
                }
            }
        }
        current_unit = saved_unit;
        current_entry = saved_entry;
        if (DAT_000922f0 != 0) {
            fill_byte_plane();
        }
        if (DAT_000922ee != 0) {
            reset_plane_and_mark_entries();
        }
        view_y = saved_y;
        view_x = saved_x;
        view_z = saved_z;
        unit->is_raised = 0;
        if (unit->attack_index != NO_VALUE) {
            unit->shots_left--;
        } else if (weapon->table_index == NO_TABLE && ammo != NULL) {
            ammo->rounds_or_fuse--;
            if (ammo->rounds_or_fuse == 0) {
                ammo->kind = -1;
            }
        }
        if (hit_unit != 0 && !current_entry->is_active
            && current_unit->unit_kind == 14) {
            play_effect(cursor_x, cursor_y, cursor_z, 120, 2, 6, 0);
        }
        if (DAT_00073a46 != 0 && current_entry->is_active
            && current_entry->side == 1) {
            entry->turns_counted = 0;
            entry->taken_over = 1;
        }
    }
    no_op(7);
    return result;
}

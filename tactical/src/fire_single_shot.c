#include "game.h"

#define NO_VALUE 0xff
#define ACTION_COST 1 /* column of action_table: time units of the action */
#define ITEM_LOAD_NONE (-1)

/*
 * @00022be0: fire one shot of the chosen action at the target cell. The
 * time units and a shot are paid, the shot is followed and its effect is
 * played, then the screen is drawn again. The burst of 0x24c90 does the
 * same three times. Result codes in step_result: 1 not enough time units,
 * 4 no shot left, 7 the shot could not be run.
 *
 * `value` is used twice: the built-in weapon, then the target row.
 */
void fire_single_shot(void)
{
    short ready;
    short item_kind;
    short saved_z;
    short turned;
    struct battle_item_kind *item;
    short hit;
    short saved_y;
    struct battle_unit *unit;
    short x;
    short value;
    short saved_x;

    if (right_clicks_taken != 0) {
        screen_mode = 1;
        cursor_kind = 0;
    } else if (left_clicks_taken == 1 && mouse_on_map != 0) {
        if (action_table[action_index][ACTION_COST]
            > current_unit->time_units) {
            step_result = 1;
            draw_unit_bars();
            return;
        }
        no_op(0);
        ready = 0;
        if (current_unit->attack_index != NO_VALUE) {
            value = current_unit->attack_index;
            item_kind = unit_attacks[value].item;
            mark_set_index = shot_params[item_kind][0];
            shot_sound = shot_params[item_kind][1];
            impact_sound = shot_params[item_kind][2];
            focus_box_size = shot_params[item_kind][3];
            if (current_unit->shots_left != 0) {
                ready = 1;
            }
        } else {
            item = &item_kinds[current_key_slot->kind];
            mark_set_index = shot_params[current_key_slot->kind][0];
            shot_sound = shot_params[current_key_slot->kind][1];
            impact_sound = shot_params[current_key_slot->kind][2];
            focus_box_size = shot_params[current_key_slot->kind][3];
            if (item->table_index != ITEM_LOAD_NONE) {
                ready = 1;
            }
            if (ammo_slot != NULL && ammo_slot->rounds_or_fuse != 0) {
                ready = 1;
            }
        }
        if (ready == 0) {
            step_result = 4;
        } else {
            turned = turn_entry_towards_point();
            if (current_unit->time_units
                < action_table[action_index][ACTION_COST]) {
                step_result = 1;
            }
            if (turned != 0 && step_result == 0) {
                set_screen_position(current_entry);
                unpack_picture(icons_picture, screen);
                draw_small_number(layer_view_mode, 15, screen + 0xbc68);
                darken_mode_block();
                draw_unit_item_panels();
                draw_unit_bars();
                shot_countdown = fire_speed + 1;
                unit = current_unit;
                value = view_y + mouse_cell_dy;
                x = view_x + mouse_cell_dx;
                if (unit->unit_kind == KIND_CELATID) {
                    show_unit_marks = 1;
                    unit_load_limit = unit->load_limit;
                    ramp_rate = 10;
                    hit = set_second_point_and_run(value, x, view_z);
                } else {
                    hit = probe_entry_at_cell(value, x, view_z);
                }
                if (hit != 0) {
                    current_unit->time_units -=
                        action_table[action_index][ACTION_COST];
                    DAT_00091fe0 = 0;
                    DAT_00091fdc = 0;
                    saved_y = view_y;
                    saved_x = view_x;
                    saved_z = view_z;
                    mouse_on_map = 0;
                    current_unit->is_raised = 1;
                    draw_view_window();
                    DAT_00073a56 = DAT_00073a1c = 1;
                    shot_accuracy = action_table[action_index][0];
                    scatter_end_point();
                    attack_damage = action_table[action_index][2];
                    attack_table_kind = action_table[action_index][3];
                    trace_shot_path(1);
                    if (current_unit->unit_kind == KIND_CELATID) {
                        show_unit_marks = 0;
                    }
                    if (attack_table_kind == 2 || attack_table_kind == 1
                        || attack_table_kind == 5) {
                        if (hit_terrain != 0 || hit_unit != 0) {
                            if (cursor_tile_type == 1
                                || cursor_tile_type == 2) {
                                step_cursor_towards_last();
                            }
                            if (attack_table_kind == 2) {
                                play_effect(cursor_x, cursor_y,
                                            cursor_z, attack_damage,
                                            2, attack_damage / 20, 0);
                            } else if (attack_table_kind == 5) {
                                play_effect(cursor_x, cursor_y,
                                            cursor_z, attack_damage,
                                            2, attack_damage / 20, 6);
                            } else {
                                if (hit_unit != 0) {
                                    raise_unit_field_72(marked_index);
                                }
                                play_effect(cursor_x, cursor_y,
                                            cursor_z, attack_damage,
                                            2, attack_damage / 30, 5);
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
                    if (DAT_000922f0 != 0) {
                        fill_byte_plane();
                    }
                    if (DAT_000922ee != 0) {
                        reset_plane_and_mark_entries();
                    }
                    view_x = saved_x;
                    view_z = saved_z;
                    view_y = saved_y;
                    current_unit->is_raised = 0;
                    if (current_unit->attack_index != NO_VALUE) {
                        current_unit->shots_left--;
                    } else if (item->table_index == ITEM_LOAD_NONE) {
                        ammo_slot->rounds_or_fuse--;
                        if (ammo_slot->rounds_or_fuse == 0) {
                            ammo_slot->kind = -1;
                        }
                    }
                    refresh_unit_view();
                    if (hit_unit != 0 && !cursor_entry->is_active
                        && cursor_entry->source->unit_kind == KIND_CYBERDISC) {
                        play_effect(cursor_x, cursor_y, cursor_z,
                                    120, 2, 6, 0);
                    }
                    draw_view_window();
                    copy_to_screen(1);
                    reselect_current_entry();
                    if (current_unit->health == 0
                        || !current_entry->is_active) {
                        screen_mode = 0;
                        cursor_kind = 0;
                        right_clicks_taken = 0;
                        left_clicks_taken = 0;
                    }
                    unpack_picture(icons_picture, screen);
                    draw_small_number(layer_view_mode, 15, screen + 0xbc68);
                    darken_mode_block();
                    draw_number_boxes();
                    if (path_shown != 0) {
                        copy_tile_transparent(screen + 0xa10, 0);
                    }
                    if (DAT_000726f0 != 0) {
                        copy_tile_transparent(screen + 0xb10, 1);
                    }
                    draw_unit_item_panels();
                    draw_unit_bars();
                } else {
                    step_result = 7;
                }
                if (current_unit->unit_kind == KIND_CELATID) {
                    show_unit_marks = 0;
                }
            }
        }
        no_op(1);
    }
    draw_unit_bars();
}

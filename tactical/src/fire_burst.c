#include "game.h"

#define NO_VALUE 0xff
#define ACTION_COST 1 /* column of action_table: time units of the action */
#define SHOTS 3 /* shots of one burst */
#define ITEM_LOAD_NONE (-1)

/*
 * @00024c90: fire a burst of up to three shots of the chosen action at
 * the target cell. Like the single action of 0x22be0, but the time units
 * are paid once, the position is kept between the shots, and the burst
 * ends early when the weapon runs dry (step_result = 4). Result codes:
 * 1 not enough time units, 4 no shot left, 7 the shot could not be run.
 * The start value of `ready` is inferred.
 */
void fire_burst(void)
{
    struct battle_item_kind *item;
    short saved_y;
    short barrel = 0;
    short saved_x;
    short fx;
    short fz;
    short ready = 0;
    short saved_z;
    short turned;
    short fy;
    short item_kind;
    short attack;
    unsigned char shot;


    if (right_clicks_taken != 0) {
        screen_mode = 1;
        cursor_kind = 0;
    } else if (left_clicks_taken != 0 && mouse_on_map != 0) {
        if (current_unit->time_units
            < action_table[action_index][ACTION_COST]) {
            step_result = 1;
            draw_unit_bars();
            return;
        }
        no_op(2);
        ready = 0;
        if (current_unit->attack_index != NO_VALUE) {
            attack = current_unit->attack_index;
            item_kind = unit_attacks[attack].item;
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
            if (action_table[action_index][ACTION_COST]
                > current_unit->time_units) {
                step_result = 1;
            }
            if (turned && step_result == 0) {
                set_screen_position(current_entry);
                if (probe_entry_at_cell(view_y + mouse_cell_dy,
                                            view_x + mouse_cell_dx,
                                            view_z) != 0) {
                    saved_point_x = point_x;
                    saved_point_y = point_y;
                    saved_point_z = point_z;
                    current_unit->time_units -=
                        action_table[action_index][ACTION_COST];
                    for (shot = 0; shot < SHOTS; shot++) {
                        set_screen_position(current_entry);
                        point_x = saved_point_x;
                        point_y = saved_point_y;
                        point_z = saved_point_z;
                        shot_accuracy = action_table[action_index][0];
                        scatter_end_point();

                        shot_countdown = fire_speed + 1;
                        DAT_00091fdc = DAT_00091fe0 = 0;
                        saved_x = view_x;
                        saved_y = view_y;
                        saved_z = view_z;
                        mouse_on_map = 0;
                        current_unit->is_raised = 1;
                        draw_view_window();
                        DAT_00073a56 = 1;
                        attack_damage = action_table[action_index][2];
                        attack_table_kind = action_table[action_index][3];
                        DAT_00073a1c = 1;
                        trace_shot_path(1);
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
                        if (hit_unit != 0 && !cursor_entry->is_active
                            && cursor_entry->source->unit_kind
                                == KIND_CYBERDISC) {
                            fy = cursor_y;
                            fx = cursor_x;
                            fz = cursor_z;
                            barrel = 1;
                        }
                        if (DAT_000922f0 != 0) {
                            fill_byte_plane();
                        }
                        if (DAT_000922ee != 0) {
                            reset_plane_and_mark_entries();
                        }
                        view_y = saved_y;
                        view_x = saved_x;
                        view_z = saved_z;
                        if (current_unit->attack_index != NO_VALUE) {
                            current_unit->shots_left--;
                            if (current_unit->shots_left == 0) {
                                step_result = 4;
                                break;
                            }
                        } else if (
                            item_kinds[current_key_slot->kind].table_index
                                   == ITEM_LOAD_NONE) {
                            ammo_slot->rounds_or_fuse--;
                            if (ammo_slot->rounds_or_fuse == 0) {
                                ammo_slot->kind = -1;
                                step_result = 4;
                                break;
                            }
                        }
                    }
                    current_unit->is_raised = 0;
                    refresh_unit_view();
                    if (barrel != 0) {
                        play_effect(fx, fy, fz, 120, 2, 6, 0);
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
            }
        }
        no_op(3);
    }
    draw_unit_bars();
}

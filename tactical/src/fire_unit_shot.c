#include "game.h"

#define NO_VALUE 0xff

/*
 * @00026980: fire one shot of the active unit at the point that is set.
 * shoot_with_unit calls it once for each shot. Without a shot left
 * (shots_left of a unit with a built-in weapon, else the counter of the
 * linked slot) the result code step_result is 4. The shot is followed by
 * trace_shot_path; attack kinds 1, 2 and 5 end in an explosion, the others
 * damage the cell and the unit that were hit. While the view stands at
 * (grid_height, grid_width) and the unit is not taken over, the explosion
 * runs with the sounds off (sounds_off).
 * Then the view is put back and the shot is paid. The single shot of
 * 0x22be0 has the same steps.
 */
void fire_unit_shot(void)
{
    short go = 0;
    short saved_x;
    short saved_z;
    short saved_y;

    no_op(8);
    if (current_unit->attack_index != NO_VALUE) {
        if (current_unit->shots_left != 0) {
            go = 1;
        }
    } else if (loaded_ammo == NULL || loaded_ammo->rounds_or_fuse != 0) {
        go = 1;
    }
    if (go == 0) {
        step_result = 4;
    } else {
        shot_countdown = fire_speed + 1;
        saved_y = view_y;
        saved_x = view_x;
        saved_z = view_z;
        if (current_entry->taken_over) {
            set_origin(current_y, current_x, current_z);
            DAT_00073a56 = 1;
        } else {
            DAT_00073a56 = 0;
        }
        DAT_00091fe0 = 0;
        DAT_00091fdc = 0;
        mouse_on_map = 0;
        current_unit->is_raised = 1;
        draw_view_window();
        DAT_00073a1c = 1;
        scatter_end_point();
        trace_shot_path(1);
        if (attack_table_kind == 2 || attack_table_kind == 1
                || attack_table_kind == 5) {
            if (hit_terrain != 0 || hit_unit != 0) {
                if (cursor_tile_type == 1 || cursor_tile_type == 2) {
                    step_cursor_towards_last();
                }
                if (DAT_00073a56 == 0 && view_y == grid_height
                        && view_x == grid_width) {
                    sounds_off = 1; /* no sounds */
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
                sounds_off = 0;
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
        if (cursor_entry->taken_over || cursor_entry->side == 0) {
            draw_view_window();
            copy_to_screen(1);
        }
        view_y = saved_y;
        view_x = saved_x;
        view_z = saved_z;
        current_unit->is_raised = 0;
        if (current_unit->attack_index != NO_VALUE) {
            current_unit->shots_left--;
        } else if (loaded_ammo != NULL) {
            loaded_ammo->rounds_or_fuse--;
            if (loaded_ammo->rounds_or_fuse == 0) {
                loaded_ammo->kind = -1;
            }
        }
    }
    no_op(9);
}

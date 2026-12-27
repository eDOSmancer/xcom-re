#include "game.h"

#define MAX_POINTS 10
#define POINT_SHORTS 30      /* three for each point */
#define NO_POINT (-1)
#define BUTTON_LEFT 0x120    /* the button that fires the list */
#define BUTTON_RIGHT 0x13b
#define BUTTON_TOP 8
#define BUTTON_BOTTOM 0x1f
#define ACTION_COST 1        /* column of action_table: time units */
#define ACTION_POWER 2       /* column of action_table: size of the blast */
#define NO_VALUE 0xff        /* attack_index: no built-in weapon */
#define FLIGHT_VALUE 60      /* goes into shot_accuracy for each part */
#define CELL_UNITS 16
#define LEVEL_UNITS 24
#define RESULT_NO_TIME 1
#define RESULT_NO_SHOT 4

/*
 * @00040ee0: plan the flight of a guided missile as a list of points,
 * triples of shorts in path_records; path_record_next is the next free one.
 * The first call puts the unit's own place into the list. The right mouse
 * button takes the last point back, or leaves the mode when none is left. A
 * click elsewhere adds the cell under the cursor, a click on the button
 * fires: the time units and one shot are paid, and the missile flies from
 * point to point until it hits something or the list ends.
 */
void plan_guided_shot(void)
{
    short i;
    short count;
    short ready;
    short weapon;
    short value;

    if (DAT_00073a24 != 0) {
        DAT_00073a24 = 0;
        path_step_count = 0;
        for (i = 0; i < POINT_SHORTS; i++) {
            path_records[i] = NO_POINT;
        }
        path_record_next = path_records;
        set_screen_position(current_entry);
        *path_record_next++ = start_x;
        *path_record_next++ = start_y;
        *path_record_next++ = start_z;
    }
    if (right_clicks_taken != 0) {
        if (path_step_count != 0) {
            path_record_next -= 3;
            path_record_next[0] = NO_POINT;
            path_record_next[1] = NO_POINT;
            path_record_next[2] = NO_POINT;
            path_step_count--;
        } else {
            screen_mode = 1;
            cursor_kind = 0;
        }
    }
    if (left_clicks_taken != 0) {
        if (saved_click_x >= BUTTON_LEFT && saved_click_x < BUTTON_RIGHT
                && saved_click_y >= BUTTON_TOP
                && saved_click_y <= BUTTON_BOTTOM && path_step_count != 0) {
            if (current_unit->time_units
                    < action_table[action_index][ACTION_COST]) {
                step_result = RESULT_NO_TIME;
            } else {
                ready = 0;
                if (current_unit->attack_index != NO_VALUE) {
                    if (current_unit->shots_left != 0) {
                        ready = 1;
                    }
                } else if (ammo_slot->rounds_or_fuse != 0) {
                    ready = 1;
                }
                if (ready != 0) {
                    if (current_unit->attack_index != NO_VALUE) {
                        weapon = current_unit->attack_index;
                        value = unit_attacks[weapon].item;
                        mark_set_index = shot_params[value][0];
                        shot_sound = shot_params[value][1];
                        impact_sound = shot_params[value][2];
                    } else {
                        mark_set_index
                                = shot_params[current_key_slot->kind][0];
                        shot_sound = shot_params[current_key_slot->kind][1];
                        impact_sound = shot_params[current_key_slot->kind][2];
                    }
                    focus_box_size = 0;
                    current_unit->time_units -=
                        action_table[action_index][ACTION_COST];
                    if (current_unit->attack_index != NO_VALUE) {
                        current_unit->shots_left--;
                    } else {
                        ammo_slot->rounds_or_fuse--;
                    }
                    path_record_next = path_records;
                    count = path_step_count;
                    path_step_count = 0;
                    draw_view_window();
                    DAT_00091fe0 = 0;
                    DAT_00091fdc = 0;
                    DAT_00073a1c = 1;
                    DAT_00073a34 = 1;
                    shot_countdown = fire_speed + 1;
                    shot_running = 1;
                    mouse_on_map = 0;
                    for (i = count; i > 0; i--) {
                        if (i == 1) {
                            DAT_00073a34 = 0;
                        }
                        start_x = *path_record_next++;
                        start_y = *path_record_next++;
                        start_z = *path_record_next++;
                        point_x = path_record_next[0];
                        point_y = path_record_next[1];
                        point_z = path_record_next[2];
                        shot_accuracy = FLIGHT_VALUE;
                        scatter_end_point();
                        trace_shot_path(1);
                        if (hit_terrain != 0 || hit_unit != 0) {
                            if (cursor_tile_type == 1
                                    || cursor_tile_type == 2) {
                                step_cursor_towards_last();
                            }
                            play_effect(cursor_x, cursor_y, cursor_z,
                                        action_table[action_index]
                                                    [ACTION_POWER],
                                        2, 10, 0);    /* 10: range */
                            break;
                        }
                        if (current_unit->attack_index == NO_VALUE) {
                            ammo_slot->kind = -1;
                        }
                    }
                    DAT_00073a34 = 0;
                    shot_running = 0;
                } else {
                    step_result = RESULT_NO_SHOT;
                }
                path_step_count = 0;
                screen_mode = 1;
                path_shown = 0;
                cursor_kind = 0;
                if (current_entry->is_active) {
                    refresh_unit_view();
                } else {
                    mark_cells_with_bit2();
                }
            }
        } else if (left_clicks_taken != 0 && mouse_on_map != 0
                && path_step_count < MAX_POINTS) {
            if (current_unit->time_units
                    < action_table[action_index][ACTION_COST]) {
                step_result = RESULT_NO_TIME;
            } else {
                point_z = view_z * LEVEL_UNITS + LEVEL_UNITS / 3;
                point_y = (view_y + mouse_cell_dy) * CELL_UNITS
                    + CELL_UNITS / 2;
                point_x = (view_x + mouse_cell_dx) * CELL_UNITS
                    + CELL_UNITS / 2;
                *path_record_next++ = point_x;
                *path_record_next++ = point_y;
                *path_record_next++ = point_z;
                path_step_count++;
            }
        }
    }
    path_shown = (path_step_count != 0);
}

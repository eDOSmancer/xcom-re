#include "game.h"

/*
 * @0001cc10: one step of a unit's move or turn while the battle loop
 * runs. sector_entries and visible_count say whether a target is set. With a
 * target the unit walks to target_cell (column, row, ?, level); without
 * one it is only stepped and, in the states 0, 3 and 5, asked for its
 * next action (plan). Either way the unit's facing facing is
 * advanced by 4 modulo 8, or put back from restore_facing, and the unit is
 * marked as done (move_done).
 */
void step_unit_move(void)
{
    if (sector_entries != 0 || visible_count != 0) {
        if (mission_state.mission_mode == 2
                && current_unit->route_index == current_unit->route_pos) {
            if (DAT_00075720 == 0) {
                visible_count = find_nearest_visible_entry();
            }
            if (visible_count != 0) {
                attack_place(target_cell[1], target_cell[0],
                             target_cell[3], 1);
            } else {
                current_unit->route_index = pick_unit_record(current_index);
            }
        }
        if (active_side == 1 && visible_count != 0 && walk_result != 6) {
            step_battle_frame();
        }
        if (reserve_time_units != 0 && walk_result != 6) {
            time_reserve = 0;
            walking = 1;
            walk_unit_path(walk_target_row, walk_target_col, current_z);
            current_unit->facing += 4;
            walking = 0;
            if (current_unit->facing > 7) {
                current_unit->facing -= 8;
            }
        }
        if (mission_state.mission_mode == 2
                && current_unit->route_index == current_unit->route_pos) {
            return;
        }
        if (walk_result == 6) {
            return;
        }
        walk_unit_route(1);
        return;
    }
    if (mission_state.mission_mode == 2
            && current_unit->route_index == current_unit->route_pos) {
        if (find_base_cell() != 0) {
            if (attack_place(target_cell[1], target_cell[0],
                             target_cell[3], 1) == 0) {
                walk_unit_path(target_cell[1], target_cell[0],
                             target_cell[3]);
                if (walk_result != 6) {
                    attack_place(target_cell[1], target_cell[0],
                                 target_cell[3], 1);
                }
            }
        } else {
            current_unit->route_index = pick_unit_record(current_index);
        }
    } else {
        if (active_side == 1) {
            step_battle_frame();
        }
        if (active_side == 1) {
            select_flagged_slot();
        }
        if (walk_result == 0 || walk_result == 5) {
            walk_unit_route(0);
            if (walk_result == 3 && walk_result != 6) {
                walk_unit_route(1);
                if (walk_result == 3 && active_side == 1) {
                    current_unit->plan = roll_unit_action_outcome();
                }
            }
            if (walk_result == 5 && side_index != 0
                    && active_side == 1) {
                current_unit->plan = roll_unit_action_outcome();
            }
        }
    }
    if (walk_result == 3 && active_side == 1 && DAT_00075720 == 0) {
        visible_count = find_nearest_visible_entry();
    }
    if (walk_result != 4 && sector_entries == 0 && visible_count == 0) {
        return;
    }
    if (active_side != 1 || walk_result == 6) {
        return;
    }
    if (DAT_00075726 == 0) {
        find_nearest_free_cell();
    }
    if (reserve_time_units == 0) {
        if (DAT_00075728 == 0) {
            search_spiral_cells(0);
        }
        reserve_time_units = walk_to_place;
        step_battle_frame();
        reserve_time_units = 0;
    } else {
        step_battle_frame();
    }
if ((reserve_time_units != 0 || walk_to_place != 0) && walk_result != 6) {
        time_reserve = 0;
        walking = 1;
        if (reserve_time_units != 0) {
            walk_unit_path(walk_target_row, walk_target_col, current_z);
            current_unit->facing += 4;
            if (current_unit->facing > 7) {
                current_unit->facing -= 8;
            }
        } else {
            walk_unit_path(place_y, place_x, place_z);
/* the stored facing is also the argument (the original uses the byte) */
            collect_sector_entries(current_x, current_y, current_z,
                         (current_unit->facing = restore_facing), 20);
        }
        walking = 0;
    }
    current_unit->move_done = 1;
}


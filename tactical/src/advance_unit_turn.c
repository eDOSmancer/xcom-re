#include "game.h"

#define DIRECTION_COUNT 8
#define FACING_TRIES 8
#define FRAMES_BEFORE_REFRESH 4
#define MODE_6 6
#define MODE_4 4
#define RANDOM_RANGE 100
#define RANDOM_LIMIT 10

/*
 * @0001d050: one step of the active unit's turn. When visible_count is set
 * the frame is stepped first. Otherwise the unit is turned eight times,
 * a direction at a time, until find_nearest_visible_entry finds something;
 * when it does the frame is stepped, else the unit goes through the
 * stored place neighbour_x/2 (walk_unit_path) and its counter route_index
 * advances. Then the frame runs once more and the unit goes back to the
 * place place_y/dc/e0 unless it is already there. At the end plan
 * is renewed when the unit is nearly out of what health allows.
 */
void advance_unit_turn(void)
{
    short moved = 0;
    short saved_x;
    short i;
    short saved_y;
    unsigned short saved_facing;
    unsigned short facing;

    if (visible_count != 0) {
        moved = step_battle_frame();
        current_unit->route_index = 0;
        current_unit->move_done = 1;
    }
    if (moved == 0) {
        for (i = 0; i < FACING_TRIES; i++) {
            facing = current_unit->facing + 1;
            if (facing == DIRECTION_COUNT) {
                facing = 0;
            }
            turn_unit_toward(current_entry, facing);
            if (DAT_00075720 == 0) {
                visible_count = find_nearest_visible_entry();
            }
            if (visible_count != 0) {
                break;
            }
        }
        if (visible_count != 0) {
            moved = step_battle_frame();
            current_unit->route_index = 0;
            current_unit->move_done = 1;
        } else {
            test_neighbour_cells();
            if (neighbour_cost != 0) {
                saved_y = current_x;
                reserve_time_units = neighbour_cost;
                saved_x = current_y;
                walk_unit_path(neighbour_y, neighbour_x, current_z);
                if (walk_result != MODE_6) {
                    moved = step_battle_frame();
                }
                saved_facing = current_unit->facing;
                if (walk_result != MODE_6) {
                    walk_unit_path(saved_x, saved_y, current_z);
                }
                reserve_time_units = 0;
                current_unit->facing = saved_facing;
            }
            if (moved == 0) {
                current_unit->move_done = 1;
            }
            current_unit->route_index++;
            if (current_unit->route_index >= FRAMES_BEFORE_REFRESH) {
                current_unit->plan = roll_unit_action_outcome();
            }
        }
    }
    if (moved == 0) {
        step_battle_frame();
        search_spiral_cells(1);
        if (walk_to_place != 0
                && (current_y != place_y
                    || current_x != place_x
                    || current_z != place_z)) {
            walking = 1;
            walk_unit_path(place_y, place_x, place_z);
            walking = 0;
            current_unit->facing = restore_facing;
            if (walk_result == MODE_4) {
                step_battle_frame();
            }
        }
    }
    if (sector_entries > 2
            || current_unit->health < current_unit->max_health * 2 / 3
            || (visible_entry_count != 0
                && random_upto(RANDOM_RANGE) < RANDOM_LIMIT)
            || current_entry->bit_6 != 0) {
        current_unit->plan = roll_unit_action_outcome();
        if (current_entry->bit_6 != 0) {
            current_unit->move_done = 0;
        }
    }
}

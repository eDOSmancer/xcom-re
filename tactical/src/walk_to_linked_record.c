#include "game.h"

#define ROUTE_POINTS ((struct spawn_point *)route_records)
#define LINK_COUNT 5
#define NO_LINK 0xff

/*
 * @0001b5a0: the sister of step_unit_move for the plan 3. While the unit
 * may still walk, the records linked to the nearest one are rated with
 * cheapest_entry_cost, and the unit goes to the best that it can reach; the
 * choice is repeated until it stands on the record. The end is the same as
 * in step_unit_move: a step of the battle frame, then the facing advanced
 * or put back.
 *
 * `previous` also keeps the time-unit reserve before the loop, and its start
 * value is never read; both are inferred from the order of the frame slots.
 */
void walk_to_linked_record(void)
{
    short best;
    struct spawn_point *point;
    short best_cost;
    short here_cost;
    short previous = 0;
    unsigned char *px;
    short link;
    short cost;
    unsigned char *py;
    unsigned char *pz;
    short i;

    if ((sector_entries == 0 || visible_entry_count == 0)
            && active_side == 1) {
        select_flagged_slot();
    }
    sector_entries = count_sector_entries(current_x, current_y, current_z);
    if (sector_entries != 0 || visible_count != 0) {
        cost = time_reserve;
        previous = cost;
        time_reserve = 0;
        if (DAT_00075726 == 0) {
            find_nearest_free_cell();
        }
        if (reserve_time_units != 0) {
            walking = 1;
            walk_unit_path(walk_target_row, walk_target_col, current_z);
            current_unit->facing += 4;
            walking = 0;
            if (current_unit->facing > 7) {
                current_unit->facing -= 8;
            }
        }
        if (previous < current_unit->time_units) {
            time_reserve = previous;
        } else {
            time_reserve = current_unit->time_units;
        }
    }
    if (walk_result != 0 && (walk_result != 3 || sector_entries == 0)) {
        return;
    }
    if (find_route_point_near(current_y, current_x, current_z) == -1) {
        return;
    }
    sector_entries = count_sector_entries(current_x, current_y, current_z);
    if (sector_entries != 0) {
        time_reserve = 0;
    }
    previous = best = -1;
    py = &path_steps[0].y;
    px = &path_steps[0].x;
    pz = &path_steps[0].level;
    while (walk_result == 0
            || (walk_result == 3 && sector_entries != 0 && previous == -1)) {
        previous = best;
        i = find_route_point_near(current_y, current_x, current_z);
        best_cost = cheapest_entry_cost(ROUTE_POINTS[i].y,
                ROUTE_POINTS[i].x,
                ROUTE_POINTS[i].level);
        best = i;
        point = &ROUTE_POINTS[i];
        here_cost = cheapest_entry_cost(current_y, current_x, current_z);
        for (i = 0; i < LINK_COUNT; i++) {
            if (point->links[i][0] != NO_LINK) {
                link = point->links[i][0];
                if ((current_entry->in_group
                        ? find_path_2x2(ROUTE_POINTS[link].y,
                        ROUTE_POINTS[link].x,
                        ROUTE_POINTS[link].level)
                        : find_path(ROUTE_POINTS[link].y,
                        ROUTE_POINTS[link].x,
                        ROUTE_POINTS[link].level)) != 0) {
                    if (count_sector_entries(
                            ROUTE_POINTS[link].x,
                            ROUTE_POINTS[link].y,
                            ROUTE_POINTS[link].level) == 0
                            || sector_entries != 0) {
                        cost = cheapest_entry_cost(
                                ROUTE_POINTS[link].y,
                                ROUTE_POINTS[link].x,
                                ROUTE_POINTS[link].level);
                        if (cost > best_cost && link != previous
                                && cheapest_entry_cost(
                                *py, *px, *pz) >= here_cost) {
                            best = link;
                            best_cost = cost;
                        }
                    }
                }
            }
        }
        point = &ROUTE_POINTS[best];
        if (point->y == current_y
                && point->x == current_x
                && point->level == current_z) {
            current_unit->move_done = 1;
            break;
        }
        walking = 1;
        walk_unit_path(point->y,
                point->x,
                point->level);
        walking = 0;
        if (walk_result == 5) {
            if (active_side == 1) {
                current_unit->plan = roll_unit_action_outcome();
            }
            break;
        }
    }
    if (walk_result == 3 && active_side == 1 && DAT_00075720 == 0) {
        visible_count = find_nearest_visible_entry();
    }
    if (walk_result != 4 && visible_count == 0) {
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
        walking = 1;
        time_reserve = 0;
        if (reserve_time_units != 0) {
            walk_unit_path(walk_target_row, walk_target_col, current_z);
            current_unit->facing += 4;
            if (current_unit->facing > 7) {
                current_unit->facing -= 8;
            }
        } else {
            walk_unit_path(place_y, place_x, place_z);
            /* the stored facing is also the argument */
            collect_sector_entries(current_x, current_y, current_z,
                    (current_unit->facing = restore_facing),
                    20);
        }
        walking = 0;
    }
    current_unit->move_done = 1;
}

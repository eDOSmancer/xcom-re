#include "game.h"

#define MODE_BUSY 6
#define MODE_WAIT 4
#define MODE_DONE 5
#define OUTCOME_PURSUE 2  /* value of plan */
#define SECTOR_RANGE 20
#define ROUTE_POINTS ((struct spawn_point *)route_records)

/*
 * @0001d2d0: one step of a unit that goes after the entry in its route_index
 * (outcome 2 of roll_unit_action_outcome). It reacts to an entry that came
 * into sight, else walks along the route records to record route_pos, from
 * which the entry can be reached, and picks another record or another action
 * when that fails. walk_result tells how the last walk ended.
 * Facings are 0 to 7: + 4 turns the unit round. `mode` says what the
 * unit may pass, as in walk_unit_route.
 * `last` is read before it is set in the first round of the route loop:
 * the original does that too.
 */
void pursue_target_entry(void)
{
    short slot;
    unsigned char mode;
    short ox;
    short done = 0;
    short i;
    short idx;
    short placed;
    short target;
    short oy;
    short level;
    struct entry14 *entry;
    struct spawn_point *point;
    short y;
    short facing;
    short last;
    short x;
    short ok;

    idx = current_unit->route_index;
    entry = &entries[idx];
    if (entry->is_active == 0
            || entry->turns_counted > current_unit->memory_turns) {
        current_unit->plan = roll_unit_action_outcome();
        if (current_unit->plan == OUTCOME_PURSUE) {
            idx = current_unit->route_index;
            entry = &entries[idx];
        }
    }
    if (current_unit->plan == OUTCOME_PURSUE) {
        time_reserve = 0;
        if (visible_count != 0) {
            done = step_battle_frame();
            walking = 1;
            if (reserve_time_units != 0) {
                if (walk_result != MODE_BUSY) {
                    walk_unit_path(walk_target_row, walk_target_col,
                            current_z);
                }
                current_unit->facing += 4;
                if (current_unit->facing > 7) {
                    current_unit->facing -= 8;
                }
            } else {
                if (DAT_00075728 == 0) {
                    search_spiral_cells(0);
                }
                if (walk_to_place != 0) {
                    if (walk_result != MODE_BUSY) {
                        walk_unit_path(place_y, place_x,
                                current_z);
                    }
                    collect_sector_entries(current_x, current_y, current_z,
                            (current_unit->facing = restore_facing),
                            SECTOR_RANGE);
                }
            }
            walking = 0;
            if (current_unit->aggression < random_upto(3)) {
                target = pick_record_for_entry(idx);
                if (target != -1) {
                    current_unit->route_pos = target;
                }
            }
            current_unit->move_done = 1;
        }
        if (done == 0 && walk_result != MODE_BUSY) {
            if (sector_entries != 0 && visible_count == 0) {
                test_neighbour_cells();
                if (neighbour_cost != 0) {
                    ox = current_y;
                    reserve_time_units = neighbour_cost;
                    oy = current_x;
                    if (walk_result != MODE_BUSY) {
                        walk_unit_path(neighbour_y, neighbour_x,
                                current_z);
                    }
                    if (walk_result != MODE_BUSY) {
                        done = step_battle_frame();
                    }
                    facing = current_unit->facing;
                    if (walk_result != MODE_BUSY) {
                        walk_unit_path(ox, oy, current_z);
                    }
                    current_unit->move_done = 1;
                    reserve_time_units = 0;
                    current_unit->facing = facing;
                }
            }
            if (walk_result != MODE_BUSY) {
                step_battle_frame();
            }
            if (done == 0 && walk_result != MODE_BUSY) {
                target = current_unit->route_pos;
                point = ROUTE_POINTS;
                point += target;
                setup_line(point->x, point->y, entry->x,
                        entry->y);
                setup_ramp(point->x, point->y,
                        point->level, entry->x, entry->y, entry->level);
                placed = 0;
                if (walk_to_target(point->x, point->y,
                        point->level, entry->x, entry->y, entry->level,
                        SECTOR_RANGE)) {
                    placed = place_entry_on_screen(entry, point->y,
                            point->x, point->level);
                }
                if (placed == 0) {
                    target = pick_record_for_entry(idx);
                    if (target == -1) {
                        current_unit->plan = roll_unit_action_outcome();
                    } else {
                        current_unit->route_pos = target;
                    }
                }
                if (current_unit->plan == OUTCOME_PURSUE) {
                    target = current_unit->route_pos;
                    slot = find_route_point_near(current_y, current_x,
                            current_z);
                    if (slot != -1) {
                        mode = 0;
                        if (current_unit->bit_1) {
                            mode = 1;
                        }
                        if (!current_entry->in_group) {
                            mode += 2;
                        }
                        if (current_unit->move_mode == 2) {
                            mode += 4;
                        }
                        if (current_unit->aggression < 2) {
                            ok = find_route(slot, target, mode, 1);
                            if (ok == 0) {
                                ok = find_route(slot, target, mode, 0);
                            }
                        } else {
                            ok = find_route(slot, target, mode, 0);
                        }
                        if (ok) {
                            i = 1;
                            walk_result = 0;
                            while (walk_result == 0 && target != last) {
                                last = record_index[i];
                                y = ROUTE_POINTS[last].y;
                                x = ROUTE_POINTS[last].x;
                                level = ROUTE_POINTS[last].level;
                                walk_unit_path(y, x, level);
                                i++;
                            }
                        }
                    }
                    if (DAT_00075720 == 0) {
                        i = find_nearest_visible_entry();
                        visible_count = i;
                    }
                    if (visible_count != 0) {
                        if (walk_result != MODE_BUSY) {
                            done = step_battle_frame();
                        }
                        if (done == 0) {
                            current_unit->move_done = 1;
                        }
                        if (current_unit->aggression < random_upto(3)) {
                            target = pick_record_for_entry(idx);
                            if (target != -1) {
                                current_unit->route_pos = target;
                            }
                        }
                    } else {
                        test_neighbour_cells();
                        if (neighbour_cost != 0) {
                            ox = current_y;
                            oy = current_x;
                            reserve_time_units = neighbour_cost;
                            if (walk_result != MODE_BUSY) {
                                walk_unit_path(neighbour_y, neighbour_x,
                                        current_z);
                            }
                            if (walk_result != MODE_BUSY) {
                                step_battle_frame();
                            }
                            facing = current_unit->facing;
                            if (walk_result != MODE_BUSY) {
                                walk_unit_path(ox, oy, current_z);
                            }
                            current_unit->facing = facing;
                            current_unit->move_done = 1;
                            reserve_time_units = 0;
                        }
                    }
                }
            }
            if (walk_result == MODE_WAIT) {
                if (DAT_00075726 == 0) {
                    find_nearest_free_cell();
                }
                walking = 1;
                if (reserve_time_units != 0) {
                    walk_unit_path(walk_target_row, walk_target_col,
                            current_z);
                    current_unit->facing += 4;
                    if (current_unit->facing > 7) {
                        current_unit->facing -= 8;
                    }
                } else {
                    if (DAT_00075728 == 0) {
                        search_spiral_cells(0);
                    }
                    if (walk_to_place != 0) {
                        walk_unit_path(place_y, place_x,
                                current_z);
                        collect_sector_entries(current_x, current_y, current_z,
                            (current_unit->facing = restore_facing),
                            SECTOR_RANGE);
                    }
                }
                walking = 0;
                current_unit->move_done = 1;
            }
        }
        if (walk_result == MODE_DONE) {
            current_unit->plan = roll_unit_action_outcome();
        }
    }
}

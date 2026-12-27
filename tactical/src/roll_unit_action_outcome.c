#include "game.h"

#define ROUTE_POINTS ((struct spawn_point *)route_records)
#define PERCENT(value, n) ((value) * (n) / 100)

/*
 * Leaves no code, but the original starts a new block of instructions where
 * it is called. Inferred: a debugging aid that was empty in the shipped game;
 * the functions next to this one have the same call.
 */
static void debug_hook(void)
{
}


/*
 * @0001c290: roll what the current unit does next. Four weights (wait,
 * patrol, attack, escape; the names are inferred from what follows) are scaled
 * by the situation and a die is rolled over their sum. The outcome 0 (go to a
 * route point), 1 (walk), 2 (go for an entry) or 3 is returned; the callers
 * keep it as the plan of the unit. 0 and 2 also set route_pos and route_index,
 * or fall back to another outcome. The part for outcome 5 is never reached:
 * nothing above it sets 5.
 */
short roll_unit_action_outcome(void)
{
    short patrol;
    short outcome;
    short attack;
    short escape;
    short plan;
    short wait;
    short record;
    short who;
    short start;
    short roll;
    short rank;
    short kind;
    short goal;
    unsigned char units;
    struct spawn_point *point;

    wait = 30;
    patrol = 12;
    attack = 20;
    escape = 15;
    debug_hook();
    plan = current_unit->plan;
    sector_entries = count_sector_entries(current_x, current_y, current_z);
    if (active_side == 2) {
        visible_count = 0;
    } else if (DAT_00075720 == 0) {
        visible_count = find_nearest_visible_entry();
    }
    visible_entry_count = count_visible_entries();
    if (sector_entries != 0 && DAT_00075726 == 0) {
        find_nearest_free_cell();
    }
    if (DAT_00075722 != 0) {
        search_spiral_cells(1);
    } else {
        walk_to_place = 0;
    }
    if (active_side == 2) {
        attack = 0;
        patrol = 0;
    }
    if (DAT_00075722 == 0) {
        patrol = 0;
        if (DAT_00075724 != 0) {
            attack = PERCENT(attack, 130);
        }
        if (DAT_00075724 != 0) {
            escape = PERCENT(escape, 80);
        }
    }
    if (visible_entry_count == 0) {
        escape = 0;
        attack = 0;
    }
    if (visible_entry_count == 1) {
        attack = PERCENT(attack, 120);
    }
    if (plan == 0) {
        if (walk_result == 5) {
            wait = PERCENT(wait, 50);
        } else {
            wait = PERCENT(wait, 110);
        }
    }
    if (plan == 1) {
        patrol = PERCENT(patrol, 110);
    }
    if (plan == 2) {
        attack = PERCENT(attack, 110);
    }
    if (plan == 3) {
        escape = PERCENT(escape, 110);
    }
    if (current_unit->health < current_unit->max_health / 3) {
        escape = PERCENT(escape, 170);
        attack = PERCENT(attack, 60);
        patrol = PERCENT(patrol, 75);
    } else if (current_unit->max_health * 2 / 3 > current_unit->health) {
        escape = PERCENT(escape, 140);
        attack = PERCENT(attack, 80);
        patrol = PERCENT(patrol, 80);
    } else if (current_unit->health < current_unit->max_health) {
        escape = PERCENT(escape, 110);
    }
    if (current_unit->aggression == 0) {
        escape = PERCENT(escape, 140);
        attack = PERCENT(attack, 70);
    }
    if (current_unit->aggression == 1) {
        patrol = PERCENT(patrol, 110);
    }
    if (current_unit->aggression == 2) {
        attack = PERCENT(attack, 140);
        escape = PERCENT(escape, 70);
    }
    if (plan == 2 && !entries[current_unit->route_index].is_active) {
        patrol = PERCENT(patrol, 150);
    }
    if (sector_entries != 0) {
        escape = escape * (10 * sector_entries + 100) / 100;
        attack = (sector_entries * 5 + 100) * attack / 100;
    } else {
        escape = escape / 2;
    }
    if (visible_count != 0) {
        attack = attack * (visible_count * 10 + 100) / 100;
    }
    if (walk_to_place != 0) {
        patrol = PERCENT(patrol, 170);
    }
    if (mission_state.mission_mode == 2) {
        escape = PERCENT(escape, 75);
        patrol = PERCENT(patrol, 60);
    }
    roll = 1 + random_upto(wait + attack + patrol + escape);
    if (roll <= escape) {
        outcome = 3;
    } else if (roll <= escape + patrol) {
        outcome = 1;
    } else if (roll <= escape + patrol + attack) {
        outcome = 2;
    } else {
        outcome = 0;
    }
    if (late_battle != 0) {
        outcome = 2;
    }
    if (outcome == 2) {
        if (nearest_entry != NULL) {
            record = pick_record_for_entry(nearest_index);
            if (record == -1) {
                outcome = 0;
            } else {
                current_unit->route_pos = record;
                current_unit->route_index = nearest_index;
            }
        } else {
            who = pick_reachable_entry();
            if (who != -1) {
                record = pick_record_for_entry(who);
            }
            if (who != -1 && record != -1) {
                current_unit->route_pos = record;
                current_unit->route_index = who;
            } else {
                outcome = 0;
            }
        }
    }
    if (outcome == 0) {
        record = find_route_point_near(current_y, current_x, current_z);
        if (record == -1) {
            outcome = 1;
        } else {
            current_unit->route_pos = record;
            current_unit->route_index = pick_unit_record(current_index);
        }
    }
    if (outcome == 5) {
        start = find_route_point_near(current_y, current_x, current_z);
        if (start != -1) {
            for (rank = 0; rank < 7; rank++) {
                if (rank == 6) {
                    kind = 5 + random_upto(5);
                } else {
                    kind = kinds_by_unit_type[current_unit->rank][rank];
                }
                point = ROUTE_POINTS;
                units = 0;
                if (current_unit->bit_1) {
                    units = 1;
                }
                if (!current_entry->in_group) {
                    units += 2;
                }
                if (current_unit->move_mode == 2) {
                    units += 4;
                }
                for (goal = 0; goal < route_count; goal++, point++) {
                    if (point->fit_kind == kind
                        && find_route(start, goal, units, 0) == 0) {
                        break;
                    }
                }
                if (goal != route_count && start != -1) {
                    current_unit->route_pos = start;
                    current_unit->route_index = goal;
                    break;
                }
            }
        }
    }
    if (outcome == 1) {
        if (mcd_records[*cell_address(current_x, current_y, current_z)]
                .grav_lift != 0) {
            outcome = 0;
        } else {
            current_unit->route_index = 0;
            if (walk_to_place != 0) {
                walking = 1;
                walk_unit_path(place_y, place_x, place_z);
                walking = 0;
                current_unit->facing = restore_facing;
                collect_sector_entries(current_x, current_y, current_z,
                    current_unit->facing, 20);
            }
        }
    }
    return outcome;
}

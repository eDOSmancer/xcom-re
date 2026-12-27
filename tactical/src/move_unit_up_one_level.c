#include "game.h"

#define MIN_TIME_UNITS 8     /* time units a unit needs to climb a level */
#define LEVEL_BLOCKED 0xff   /* tu_cost of a tile that cannot be entered */
#define LEVEL_HEIGHT 24      /* a level is 24 pixels high */
#define STEP_DOWN_LIMIT (-8) /* ground below this is animated in part */
#define ARRIVE_LIMIT (-2)    /* ground above this is animated on arrival */
#define PARTS 4              /* entries of a unit that takes four cells */

/*
 * @00029fd0: the active unit (current_unit, entry current_entry) moves up
 * one level at (current_y, current_x, current_z), when the mode
 * screen_mode allows it. It needs the time units, and either a gravity
 * lift in its cell and the one above (all four cells for a large unit), or
 * no floor under it and a tile above that it can enter. The cell above must
 * be free. The animation is run when the view is visible, then the unit is
 * moved, the mode ends unless it goes on, and the view is redrawn. With too
 * few time units it sets step_result to 1.
 */
void move_unit_up_one_level(void)
{
    struct mcd_rec *rec;
    struct entry14 *entry;
    unsigned char *cell;
    short i;
    short level;
    short ok;

    ok = 0;
    if ((screen_mode == 1 || screen_mode == 3 || screen_mode == 5
            || screen_mode == 7 || screen_mode == 17)
            && reselecting == 0 && current_z + 1 < grid_levels) {
        if (current_unit->time_units >= MIN_TIME_UNITS) {
            cell = cell_address(current_x, current_y,
                    current_z);
            rec = &mcd_records[cell[0]];
            if (current_entry->in_group) {
                if (rec->grav_lift != 0) {
                    ok = 1;
                    for (i = 1; i < PARTS; i++) {
                        entry = &current_entry[i];
                        cell = cell_address(entry->x,
                                entry->y, entry->level);
                        rec = &mcd_records[cell[0]];
                        if (rec->grav_lift == 0) {
                            ok = 0;
                        }
                    }
                    if (ok != 0) {
                        for (i = 0; i < PARTS; i++) {
                            entry = &current_entry[i];
                            cell = cell_address(entry->x,
                                    entry->y, entry->level + 1);
                            rec = &mcd_records[cell[0]];
                            if (rec->grav_lift == 0) {
                                ok = 0;
                            }
                        }
                    }
                }
            } else if (rec->grav_lift != 0) {
                cell = cell_address(current_x, current_y,
                        current_z + 1);
                rec = &mcd_records[cell[0]];
                if (rec->grav_lift != 0) {
                    ok = 1;
                }
            }
            if (ok == 0) {
                /* no lift: walk up where there is no floor */
                if (current_entry->in_group) {
                    ok = 1;
                    for (i = 0; i < PARTS; i++) {
                        entry = &current_entry[i];
                        cell = cell_address(entry->x,
                                entry->y, entry->level);
                        rec = &mcd_records[cell[0]];
                        if (rec->no_floor == 0) {
                            ok = 0;
                        }
                    }
                    if (ok != 0) {
                        for (i = 0; i < PARTS; i++) {
                            entry = &current_entry[i];
                            cell = cell_address(entry->x,
                                    entry->y, entry->level + 1);
                            if (cell[3] != 0) {
                                rec = &mcd_records[cell[3]];
                            } else {
                                rec = &mcd_records[cell[0]];
                            }
                            if (rec->tu_cost[current_unit->move_mode]
                                    == LEVEL_BLOCKED) {
                                ok = 0;
                            }
                        }
                    }
                } else if (rec->no_floor != 0) {
                    cell = cell_address(current_x,
                            current_y, current_z + 1);
                    if (cell[3] != 0) {
                        rec = &mcd_records[cell[3]];
                    } else {
                        rec = &mcd_records[cell[0]];
                    }
                    if (rec->tu_cost[current_unit->move_mode]
                            != LEVEL_BLOCKED) {
                        ok = 1;
                    }
                }
            }
            if (ok != 0) {
                if (entry_occupies(current_y, current_x, current_z + 1,
                        current_entry)) {
                    ok = 0;
                }
                if (current_entry->in_group) {
                    if (entry_occupies(current_entry[1].y,
                            current_entry[1].x,
                            current_entry[1].level + 1, &current_entry[1])) {
                        ok = 0;
                    }
                    if (entry_occupies(current_entry[2].y,
                            current_entry[2].x,
                            current_entry[1].level + 1, &current_entry[2])) {
                        ok = 0;
                    }
                    if (entry_occupies(current_entry[3].y,
                            current_entry[3].x,
                            current_entry[1].level + 1, &current_entry[3])) {
                        ok = 0;
                    }
                    if (test_wall_below(current_y, current_x,
                            current_z + 1, current_entry) != 0) {
                        return;
                    }
                }
            }
            if (ok == 0) {
                return;
            }
            if (screen_mode == 3 || screen_mode == 5 || screen_mode == 7) {
                screen_mode = 1;
                cursor_kind = 0;
            }
            if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
                cell = cell_address(current_x, current_y,
                        current_z + 1);
                if (cell[3] != 0) {
                    rec = &mcd_records[cell[3]];
                } else {
                    rec = &mcd_records[cell[0]];
                }
                level = LEVEL_HEIGHT - 8;
                if (rec->t_level < STEP_DOWN_LIMIT) {
                    level = rec->t_level + LEVEL_HEIGHT;
                }
                step_unit_to_level(level);
            }
            current_entry->level++;
            current_z++;
            if (current_entry->in_group) {
                for (i = 1; i < PARTS; i++) {
                    current_entry[i].level++;
                }
            }
            current_unit->height = -2;
            cell = cell_address(current_x, current_y,
                    current_z);
            if (cell[3] != 0) {
                rec = &mcd_records[cell[3]];
            } else {
                rec = &mcd_records[cell[0]];
            }
            if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
                if (rec->t_level > ARRIVE_LIMIT) {
                    step_unit_to_level(rec->t_level);
                } else {
                    view_z = current_entry->level;
                }
            }
            rec = &mcd_records[cell[0]];
            if (rec->no_floor == 0) {
                current_unit->bit_2 = 0;
            }
            if (cell[3] != 0) {
                rec = &mcd_records[cell[3]];
            }
            current_unit->height = rec->t_level;
            current_unit->time_units -= MIN_TIME_UNITS;
            refresh_unit_view();
            reselect_current_entry();
            if (current_unit->health == 0 || !current_entry->is_active) {
                screen_mode = 0;
                cursor_kind = 0;
                right_clicks_taken = 0;
                left_clicks_taken = 0;
            }
        } else {
            step_result = 1;
        }
    }
}

#include "game.h"

/*
 * @0002a5b0: the unit at current_unit tries to take one step down on the
 * map (to the level below its position). Only in the modes 1, 3, 5, 7 and
 * 0x11. The floor must be a gravity lift or the unit must be falling; the
 * neighbours are the three entries of current_entry after the first.
 */
void try_unit_step(void)
{
    short found = 0;
    short c;
    unsigned char *cell;
    struct mcd_rec *rec;
    struct entry14 *e;

    if (screen_mode != 1 && screen_mode != 3 && screen_mode != 5
        && screen_mode != 7 && screen_mode != 0x11) {
        return;
    }
    if (reselecting != 0) {
        return;
    }
    if (current_unit->time_units >= 8) {
        cell = cell_address(current_x, current_y,
                                             current_z);
        rec = &mcd_records[cell[0]];
        if (current_entry->in_group != 0) {
            if (rec->grav_lift != 0 && current_z > 0) {
                found = 1;
                for (c = 1; c < 4; c++) {
                    e = &current_entry[c];
                    cell = cell_address(e->x, e->y,
                                                         e->level);
                    rec = &mcd_records[cell[0]];
                    if (rec->grav_lift == 0) {
                        found = 0;
                    }
                }
                if (found != 0) {
                    for (c = 0; c < 4; c++) {
                        e = &current_entry[c];
                        cell = cell_address(e->x, e->y,
                                                             e->level - 1);
                        rec = &mcd_records[cell[0]];
                        if (rec->grav_lift == 0) {
                            found = 0;
                        }
                    }
                }
            }
        } else if (rec->grav_lift != 0) {
            if (current_z > 0) {
                cell = cell_address(current_x, current_y,
                                                     current_z - 1);
                rec = &mcd_records[cell[0]];
                if (rec->grav_lift != 0) {
                    found = 1;
                }
            }
        }
        if (found == 0) {
            if (current_unit->bit_1 != 0 && current_unit->is_kneeling == 0
                && current_entry->level != 0) {
                cell = cell_address(
                    current_x, current_y, current_z - 1);
                rec = &mcd_records[cell[0]];
                if (rec->no_floor != 0) {
                    found = 1;
                }
                if (current_entry->in_group != 0 && found != 0) {
                    found = 1;
                    for (c = 1; c < 4; c++) {
                        e = &current_entry[c];
                        cell = cell_address(e->x, e->y,
                                                             e->level - 1);
                        rec = &mcd_records[cell[0]];
                        if (rec->no_floor == 0) {
                            found = 0;
                        }
                    }
                }
            }
        }
        if (found != 0) {
            if (entry_occupies(current_y, current_x, current_z - 1,
                               current_entry) != 0) {
                found = 0;
            }
            if (current_entry->in_group != 0) {
                if (entry_occupies(current_entry[1].y,
                                   current_entry[1].x,
                                   current_entry[1].level - 1,
                                   &current_entry[1]) != 0) {
                    found = 0;
                }
                if (entry_occupies(current_entry[2].y,
                                   current_entry[2].x,
                                   current_entry[1].level - 1,
                                   &current_entry[2]) != 0) {
                    found = 0;
                }
                if (entry_occupies(current_entry[3].y,
                                   current_entry[3].x,
                                   current_entry[1].level - 1,
                                   &current_entry[3]) != 0) {
                    found = 0;
                }
                if (test_wall_below(current_y, current_x, current_z - 1,
                                 current_entry) != 0) {
                    return;
                }
            }
        }
        if (found == 0) {
            return;
        }
        if (screen_mode == 3 || screen_mode == 5 || screen_mode == 7) {
            screen_mode = 1;
            cursor_kind = 0;
        }
        if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
            step_unit_to_level(-16);
        }
        current_z--;
        current_entry->level--;
        if (current_entry->in_group != 0) {
            for (c = 1; c < 4; c++) {
                current_entry[c].level--;
            }
        }
        current_unit->height = 2;
        cell = cell_address(current_x, current_y,
                                             current_z);
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
        } else {
            rec = &mcd_records[cell[0]];
        }
        if (DAT_00073a46 == 0 || DAT_000726f2 == 0) {
            step_unit_to_level(rec->t_level);
        }
        rec = &mcd_records[cell[0]];
        if (rec->no_floor != 0) {
            current_unit->bit_2 = 1;
        }
        current_unit->height = rec->t_level;
        current_unit->time_units -= 8;
        refresh_unit_view();
        reselect_current_entry();
        if (current_unit->health == 0 || current_entry->is_active == 0) {
            screen_mode = 0;
            cursor_kind = 0;
            right_clicks_taken = 0;
            left_clicks_taken = 0;
        }
    } else {
        step_result = 1;
    }
}

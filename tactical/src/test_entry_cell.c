#include "game.h"

#define RESULT_BAD 1
#define RESULT_HIT 2
#define LOW_FLOOR (-0x10)

/*
 * @0003c8a0: can the unit of entry self move from the cell (x, y, z) =
 * (second, first, third argument) to (q2, q1, q3)? The answer is 0 for
 * yes, 1 for blocked (outside the map, occupied, no floor, wrong lift)
 * and 2 when check_step_walls reports a hit on the way. Sets the cost of
 * the step in step_cost: 8 for a change of level, and a half more for a
 * diagonal (even kinds are straight).
 */
short test_entry_cell(short y, short x, short z, short kind, short q1,
        short q2, short q3, struct entry14 *self)
{
    struct mcd_rec *rec;
    short result = 0;
    short hit = 0;
    short bad = 0;
    struct battle_unit *unit;
    unsigned char *cell;

    unit = self->source;
    if (q1 < 0 || q1 >= grid_height || q2 < 0 || q2 >= grid_width ||
            q3 < 0 || q3 >= grid_levels) {
        result = RESULT_BAD;
    } else {
        if (z == q3) {
            hit = check_step_walls(y, x, z, q1, q2, kind, unit->move_mode);
        }
        if (DAT_000726bc == 0) {
            bad = entry_occupies(q1, q2, q3, self);
        }
        if (bad == 0) {
            if (hit != 0) {
                cell = cell_address(x, y, z);
                if (cell[3] != 0) {
                    rec = &mcd_records[cell[3]];
                } else {
                    rec = &mcd_records[cell[0]];
                }
                if (rec->t_level <= LOW_FLOOR) {
                    hit = check_step_walls(y, x, z - 1, q1, q2, kind,
                            unit->move_mode);
                }
            }
            if (hit == 0) {
                bad = add_cell_costs(q2, q1, q3, unit->move_mode);
                if (bad == 0) {
                    if (!self->in_group || self->part == 0) {
                        cell = cell_address(x, y, z);
                        if (cell[3] != 0) {
                            rec = &mcd_records[cell[3]];
                        } else {
                            rec = &mcd_records[cell[0]];
                        }
                        bad = check_level_step(q1, q2, q3, rec->t_level);
                    }
                }
            }
            if (bad == 0 && z != q3) {
                step_cost = 8;
                if (unit->bit_1) {
                    if (z < q3) {
                        cell = cell_address(x, y, z);
                        rec = &mcd_records[cell[0]];
                        if (rec->no_floor == 0) {
                            bad = 1;
                        }
                        if (bad == 0) {
                            cell = cell_address(x, y, z + 1);
                            if (cell[3] != 0) {
                                rec = &mcd_records[cell[3]];
                            } else {
                                rec = &mcd_records[cell[0]];
                            }
                            if (rec->t_level < -2) {
                                bad = 1;
                            }
                        }
                    } else {
                        cell = cell_address(x, y, q3);
                        rec = &mcd_records[cell[0]];
                        if (rec->no_floor == 0) {
                            bad = 1;
                        }
                    }
                }
                if (!unit->bit_1 || (unit->bit_1 && bad == 1)) {
                    cell = cell_address(x, y, z);
                    rec = &mcd_records[cell[0]];
                    bad = 0;
                    if (rec->grav_lift == 0) {
                        bad = 1;
                    }
                    cell = cell_address(x, y, q3);
                    rec = &mcd_records[cell[0]];
                    if (rec->grav_lift == 0) {
                        bad = 1;
                    }
                }
            }
        }
        if (kind == 1 || kind == 3 || kind == 5 || kind == 7) {
            step_cost = step_cost + step_cost / 2;
        }
        if (bad != 0) {
            result = RESULT_BAD;
        }
        if (hit != 0) {
            result = RESULT_HIT;
        }
    }
    return result;
}

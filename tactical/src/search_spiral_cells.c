#include "game.h"

#define SPIRAL_CELLS 25     /* cells searched, nearest first */
#define SIDES 8             /* the sides of a cell: two cells per direction */
#define MIN_LAYERS 4        /* layers of the shape that make a cell solid */
#define LAYERS 12
#define WORST_COST 255      /* costs must be below this */

/* A side of a cell as it is looked at: the offset of the neighbour, the
 * byte of the cell that is looked at, and the bit it sets in the mask. */
struct cell_side {
    short dx;
    short dy;
    short part;
    short bit;
};

/*
 * @00041ec0: look for the cell that is nearest to the origin
 * (current_y, current_x) from which something on it can be reached.
 * The cells around the origin are tried in the order of a spiral. For each
 * one the 8 sides are tested: a side counts when its cell holds a solid
 * tile (and, when strict, one that does not stop the sight and lies on the
 * ground) and set_path_points accepts the move. The cost of the cell is
 * 1 at the origin or the answer of find_path_2x2 / find_path, and has to
 * be better than the best so far and within the unit's time_units. The
 * facing follows from the sides found. The cell is kept when no enemy entry
 * is in the sector it faces, or when one of them is on a side that is
 * covered. The result is in walk_to_place (cost, 0 = nothing), place_x,
 * place_y, place_z (cell) and restore_facing (direction).
 */
void search_spiral_cells(short strict)
{
    short row;
    short best = WORST_COST;
    struct cell_side sides[SIDES] = {
        { 0, 0, 1, 1 }, { -1, 0, 3, 1 }, { 0, 0, 2, 2 }, { 0, -1, 3, 2 },
        { 0, 1, 2, 4 }, { 0, 1, 3, 4 }, { 1, 0, 1, 8 }, { 1, 0, 3, 8 }
    };
    short origin_row = current_y;
    short clear;
    short m;
    short origin_col = current_x;
    short k;
    short j;
    unsigned char *cell;
    struct entry14 *entry;
    short hit;
    short i;
    short col;
    struct mcd_rec *rec;
    short found;
    short side;
    short mask;
    short cost;
    short count;
    short offsets[SPIRAL_CELLS][2] = {
        { 0, 0 },
        { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 },
        { 1, 1 }, { 1, -1 }, { -1, -1 }, { -1, 1 },
        { 2, 0 }, { -2, 0 }, { 0, 2 }, { 0, -2 },
        { 2, 1 }, { 2, -1 }, { -2, 1 }, { -2, -1 },
        { 1, 2 }, { 1, -2 }, { -1, 2 }, { -1, -2 },
        { 2, 2 }, { 2, -2 }, { -2, 2 }, { -2, -2 }
    };
    short y2;
    short x2;
    short dir;

    if (DAT_00071c4c != 0) {
        trace_point(11);
    }
    DAT_00075728 = 1;
    walk_to_place = 0;
    for (i = 0; i < SPIRAL_CELLS; i++) {
        row = origin_row + offsets[i][0];
        if (row > 0 && row < grid_height) {
            col = origin_col + offsets[i][1];
            if (col > 0 && col < grid_width) {
                found = 0;
                mask = 0;
                for (j = 0; j < SIDES; j++) {
                    y2 = row + sides[j].dy;
                    cell = cell_address(col + sides[j].dx,
                                                         y2, current_z);
                    cell += sides[j].part;
                    if (*cell == 0) {
                        continue;
                    }
                    rec = &mcd_records[*cell];
                    if (strict != 0 && (rec->stop_los != 0
                            || rec->t_level != 0)) {
                        continue;
                    }
                    count = 0;
                    for (k = 0; k < LAYERS; k++) {
                        if (rec->loft[k] != 0) {
                            count++;
                            if (count >= MIN_LAYERS) {
                                if (strict != 0) {
                                    if (sides[j].dx == 0 && sides[j].dy == 0) {
                                        if (sides[j].part == 1) {
                                            x2 = col + 1;
                                            y2 = row;
                                        } else {
                                            x2 = col;
                                            y2 = row + 1;
                                        }
                                    } else {
                                        x2 = col + sides[j].dx;
                                        y2 = row + sides[j].dy;
                                    }
                                    if (set_path_points(col, row, x2, y2)
                                            != 0) {
                                        mask |= sides[j].bit;
                                        found = 1;
                                    }
                                } else {
                                    mask |= sides[j].bit;
                                    found = 1;
                                }
                                break;
                            }
                        }
                    }
                }
                if (found != 0) {
                    if (row == current_y && col == current_x) {
                        cost = 1;
                    } else if (current_entry->in_group) {
                        cost = find_path_2x2(row, col, current_z);
                    } else {
                        cost = find_path(row, col, current_z);
                    }
                    if (cost != 0 && cost < best
                            && cost <= current_unit->time_units) {
                        clear = 1;
                        hit = 0;
                        if (mask & 1) {
                            dir = 6;
                        }
                        if (mask & 2) {
                            dir = 0;
                        }
                        if (mask & 4) {
                            dir = 4;
                        }
                        if (mask & 8) {
                            dir = 2;
                        }
                        entry = entries;
                        for (m = 0; m < 80; m++, entry++) {
                            if (entry->is_active
                                    && ((active_side == 1 && entry->side == 0)
                                        || (active_side == 2
                                            && entry->side == 1))
                                    && current_unit->memory_turns
                                       >= entry->turns_counted
                                    && in_sector(row, col, entry->y, entry->x,
                                                 dir) != 0) {
                                clear = 0;
                                side = offset_direction(row, col, entry->y,
                                                        entry->x);
                                if ((mask & 1) && side >= 5 && side <= 7) {
                                    hit = 1;
                                }
                                /* sic: no side is both below 2 and 7 */
                                if ((mask & 2) && side <= 1 && side == 7) {
                                    hit = 1;
                                }
                                if ((mask & 4) && side >= 3 && side <= 5) {
                                    hit = 1;
                                }
                                if ((mask & 8) && side >= 1 && side <= 3) {
                                    hit = 1;
                                }
                                if (hit != 0) {
                                    break;
                                }
                            }
                        }
                        if (clear != 0 || hit != 0) {
                            place_y = row;
                            place_x = col;
                            walk_to_place = cost;
                            restore_facing = dir;
                            place_z = current_z;
                            best = cost;
                        }
                    }
                }
            }
        }
        if (walk_to_place != 0) {
            break;
        }
    }
}

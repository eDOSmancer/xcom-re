#include "game.h"

/*
 * @00041c20: looks for the cell nearest to the origin (current_y,
 * current_x) that a unit can reach in as few steps as possible. The 25
 * offsets of a 5x5 square round the origin are tried in order, the first
 * (0, 0) being skipped. A cell on the map that costs less than the best so
 * far, and no more than the unit's time_units, is kept when no entry of the
 * other side that may know of the unit has a free line from it: it is stored
 * in walk_target_row / walk_target_col / walk_target_z / reserve_time_units,
 * and the search stops at the first one that is found.
 */
void find_nearest_free_cell(void)
{
    short row;
    short origin_row = current_y;
    short cost;
    short origin_col = current_x;
    short row_to;
    short best = 0xff;
    short i;
    short level_to;
    short k;
    short col;
    short col_to;
    /* (row, column) offsets of the 5x5 square, nearest first */
    short offsets[25][2] = {
        { 0, 0 }, { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 },
        { 1, 1 }, { 1, -1 }, { -1, -1 }, { -1, 1 },
        { 2, 0 }, { -2, 0 }, { 0, 2 }, { 0, -2 },
        { 2, 1 }, { 2, -1 }, { -2, 1 }, { -2, -1 },
        { 1, 2 }, { 1, -2 }, { -1, 2 }, { -1, -2 },
        { 2, 2 }, { 2, -2 }, { -2, 2 }, { -2, -2 }
    };
    struct entry14 *entry;

    if (DAT_00071c4c != 0) {
        trace_point(10);
    }
    DAT_00075726 = 1;
    reserve_time_units = 0;
    for (i = 1; i < 25; i++) {
        row = origin_row;
        row += offsets[i][0];
        if (row > 0 && row < grid_height) {
            col = origin_col + offsets[i][1];
            if (col > 0 && col < grid_width) {
                if (current_entry->in_group) {
                    cost = find_path_2x2(row, col, current_z);
                } else {
                    cost = find_path(row, col, current_z);
                }
                if (cost != 0 && cost < best
                        && cost <= current_unit->time_units) {
                    entry = entries;
                    for (k = 0; k < 80; k++, entry++) {
                        if (entry->is_active
                                && ((active_side == 1 && entry->side == 0)
                                || (active_side == 2
                                && entry->side == 1))
                                && current_unit->memory_turns
                                        >= entry->turns_counted) {
                            row_to = entry->y;
                            col_to = entry->x;
                            level_to = entry->level;
                            setup_line(col, row, col_to, row_to);
                            setup_ramp(col, row, current_z, col_to,
                                    row_to, level_to);
                            if (walk_to_target(col, row, current_z, col_to,
                                    row_to, level_to, 20) != 0) {
                                break;
                            }
                        }
                    }
                    if (k == 80) {
                        walk_target_row = row;
                        walk_target_col = col;
                        reserve_time_units = cost;
                        walk_target_z = current_z;
                        best = cost;
                    }
                }
            }
        }
        if (reserve_time_units != 0) {
            break;
        }
    }
}

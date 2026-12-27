#include "game.h"

#define CELLS 10
#define CELL_FIELDS 4  /* y, x, z, ring number */

/*
 * @0003cfa0: scan_ring_cells for a unit of four entries (self[0..3]). The
 * ten ring cells in neighbour_cells (four shorts each: y, x, z, ring number;
 * -1 in one of the first three: no cell) are tried in turn. The first one on
 * which all four entries can stand and that is no node of the path yet is
 * taken; when it has a flag in cell_scores, the cell after it is tried too
 * and the better of the two is taken. It goes to cell 0. Returns 0 when there
 * is one, 1 when no cell passes, 2 when the last cell did not pass but one
 * that did was on the path already. Without a cell, cell 0 gets whatever the
 * four variables hold; the caller does not read it then.
 */
short scan_ring_cells_2x2(short y0, short x0, short h, short y, short x,
        short z, struct entry14 *self)
{
    short result;
    short i;
    short keep_z;
    short changed = 0;
    short next_z;
    short keep_ring;
    short next_y;
    short keep_y;
    short next_x;
    short next_ring;
    short blocked;
    short prev_flag;
    short keep_x;
    short *cell;

    fill_cell_scores(y0, x0, h, y, x, z);
    for (cell = neighbour_cells, i = 0; i < CELLS; i++, cell += CELL_FIELDS) {
        if (cell[0] < grid_height - 1 && cell[1] < grid_width - 1) {
            result = 0;
        } else {
            result = 1;
        }
        if (cell[0] == -1 || cell[1] == -1 || cell[2] == -1) {
            result = 1;
        }
        if (result == 0) {
            result = test_entry_cell(y, x, z, cell[3], cell[0], cell[1],
                    cell[2], self);
        }
        if (result == 0) {
            result = test_entry_cell(y + 1, x, z, cell[3], cell[0] + 1,
                    cell[1], cell[2], self + 1);
        }
        if (result == 0) {
            result = test_entry_cell(y, x + 1, z, cell[3], cell[0],
                    cell[1] + 1, cell[2], self + 2);
        }
        if (result == 0) {
            result = test_entry_cell(y + 1, x + 1, z, cell[3], cell[0] + 1,
                    cell[1] + 1, cell[2], self + 3);
        }
        if (result == 0) {
            result = test_wall_below(cell[0], cell[1], z, self);
        }
        if (result == 0) {
            result = find_triple_entry(cell[0], cell[1], cell[2]);
            if (result == 0) {
                keep_y = neighbour_cells[i * CELL_FIELDS];
                keep_x = neighbour_cells[i * CELL_FIELDS + 1];
                keep_z = neighbour_cells[i * CELL_FIELDS + 2];
                keep_ring = neighbour_cells[i * CELL_FIELDS + 3];
                if (i < CELLS - 1 && cell_scores[i] != 0) {
                    next_y = neighbour_cells[i * CELL_FIELDS + 4];
                    next_x = neighbour_cells[i * CELL_FIELDS + 5];
                    next_z = neighbour_cells[i * CELL_FIELDS + 6];
                    next_ring = neighbour_cells[i * CELL_FIELDS + 7];
                    if (next_y < grid_height - 1 && next_x < grid_width - 1) {
                        blocked = 0;
                    } else {
                        blocked = 1;
                    }
                    if (blocked == 0) {
                        blocked = test_entry_cell(y, x, z, next_ring, next_y,
                                next_x, next_z, self);
                    }
                    if (blocked == 0) {
                        blocked = test_entry_cell(y + 1, x, z, next_ring,
                                next_y + 1, next_x, next_z, self + 1);
                    }
                    if (blocked == 0) {
                        blocked = test_entry_cell(y, x + 1, z, next_ring,
                                next_y, next_x + 1, next_z, self + 2);
                    }
                    if (blocked == 0) {
                        blocked = test_entry_cell(y + 1, x + 1, z, next_ring,
                                next_y + 1, next_x + 1, next_z, self + 3);
                    }
                    if (blocked == 0) {
                        blocked = test_wall_below(next_y, next_x, next_z,
                                self);
                    }
                    if (blocked == 0) {
                        probe_cells_around(y0, x0, h, keep_y, keep_x,
                                keep_z, self);
                        prev_flag = cell_scores[0];
                        probe_cells_around(y0, x0, h, next_y, next_x,
                                next_z, self);
                        if (prev_flag > cell_scores[0]) {
                            keep_y = next_y;
                            keep_x = next_x;
                            keep_z = next_z;
                            keep_ring = next_ring;
                        }
                    }
                }
                break;
            } else {
                changed = 1;
            }
        }
    }
    neighbour_cells[0] = keep_y;
    neighbour_cells[1] = keep_x;
    neighbour_cells[2] = keep_z;
    neighbour_cells[3] = keep_ring;
    if (result == 1 && changed == 1) {
        result = 2;
    }
    return result;
}

#include "game.h"

#define CELLS 10
#define CELL_FIELDS 4  /* y, x, z, ring number */

/*
 * @0003b4c0: scan the ten ring cells in neighbour_cells (four shorts each:
 * y, x, z, ring number; -1 in one of the first three: no cell). The first
 * cell that passes test_entry_cell and has no entry on it is taken; when it
 * has a flag in cell_scores, the cell after it is tried too and the better
 * of the two is taken. It goes to cell 0. Returns 0 when there is one, 1
 * when no cell passes the test, 2 when an entry stood on one that did.
 */
short scan_ring_cells(short x0, short y0, short h, short y,
                      short x, short z, struct entry14 *self)
{
    short result;
    short i;
    short changed = 0;
    short next_z;
    short keep_z;
    short keep_ring;
    short keep_x;
    short next_y;
    short keep_y;
    short next_x;
    short next_ring;
    short *cell;
    short prev_flag;

    fill_cell_scores(x0, y0, h, y, x, z);
    for (cell = neighbour_cells, i = 0; i < CELLS; i++, cell += CELL_FIELDS) {
        if (cell[0] == -1 || cell[1] == -1 || cell[2] == -1) {
            result = 1;
        } else {
            result = test_entry_cell(y, x, z, cell[3],
                                     cell[0], cell[1], cell[2], self);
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
                    if (test_entry_cell(y, x, z, next_ring, next_y, next_x,
                            next_z, self) == 0) {
                        scan_cells_for_entry(x0, y0, h, keep_y, keep_x,
                                keep_z, self);
                        prev_flag = cell_scores[0];
                        scan_cells_for_entry(x0, y0, h, next_y, next_x,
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

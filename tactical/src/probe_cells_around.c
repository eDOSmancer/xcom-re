#include "game.h"

#define CELLS 10
#define CELL_FIELDS 4  /* y, x, z, ring number */

/*
 * @0003d3f0: marks the point (y0, x0, h), then walks the ten cells of
 * neighbour_cells. A cell inside the limits is probed at four points: its own,
 * one row down, one column right and both; each probe is tried only when
 * the earlier ones answered 0. self[1..3] are the entries for the three
 * other points. The walk stops at the first cell that answers 0, and the
 * score of that cell is copied to the first slot of cell_scores.
 */
void probe_cells_around(short y0, short x0, short h, short y, short x,
                        short z, struct entry14 *self)
{
    short i;
    short answer;
    short *cell = neighbour_cells;

    fill_cell_scores(y0, x0, h, y, x, z);
    for (i = 0; i < CELLS; i++) {
        if (cell[0] < grid_height - 1 && cell[1] < grid_width - 1) {
            answer = 0;
        } else {
            answer = 1;
        }

        if (answer == 0) {
            answer = test_entry_cell(y, x, z, cell[3], cell[0], cell[1],
                                  cell[2], self);
        }
        if (answer == 0) {
            answer = test_entry_cell(y + 1, x, z, cell[3], cell[0] + 1,
                                  cell[1], cell[2], self + 1);
        }
        if (answer == 0) {
            answer = test_entry_cell(y, x + 1, z, cell[3], cell[0],
                                  cell[1] + 1, cell[2], self + 2);
        }
        if (answer == 0) {
            answer = test_entry_cell(y + 1, x + 1, z, cell[3], cell[0] + 1,
                                  cell[1] + 1, cell[2], self + 3);
        }
        if (answer == 0) {
            answer = test_wall_below(cell[0], cell[1], cell[2], self);
        }
        if (answer == 0) {
            break;
        }
        cell += CELL_FIELDS;
    }
    cell_scores[0] = cell_scores[i];
}

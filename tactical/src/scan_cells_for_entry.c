#include "game.h"

#define CELLS 10
#define CELL_FIELDS 4  /* y, x, z, ring number */

/*
 * @0003cc50: marks the point (x0, y0, h) and then walks the ten cells of
 * neighbour_cells while test_entry_cell answers nonzero for each. The score
 * of the
 * cell where the walk stopped is copied to the first slot of cell_scores.
 */
void scan_cells_for_entry(int x0, int y0, int h, short y, int x, int z,
                          struct entry14 *self)
{
    short *cell = neighbour_cells;
    short i;

    fill_cell_scores(x0, y0, h, y, x, z);
    for (i = 0; i < CELLS; i++) {
        if (test_entry_cell(y, x, z, cell[3], cell[0], cell[1], cell[2],
                         self) == 0) {
            break;
        }
        cell += CELL_FIELDS;
    }
    cell_scores[0] = cell_scores[i];
}

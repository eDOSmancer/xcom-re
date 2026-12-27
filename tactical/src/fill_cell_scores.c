#include <stdlib.h>
#include "game.h"

/*
 * @0003b9d0: fills cell_scores with one score for each of the ten cells in
 * neighbour_cells.
 */
void fill_cell_scores(short y0, short x0, short h, short y, short x, short z)
{
    short *cell;
    short *score;
    short i;
    short v;

    v = 0;
    cell = neighbour_cells;
    list_cell_neighbours(y, x, z);
    score = cell_scores;
    for (i = 0; i < 10; i++) {
        if (cell[0] == -1 || cell[1] == -1 || cell[2] == -1) {
            *score = 1000;
        } else {
            if (same_level_target == 0 || DAT_00073a46 != 0) {
                v = count_floorless_above(x, y, z, cell[1], cell[0], cell[2]);
            }
            *score = setup_line_and_sum(cell[0], cell[1], y0, x0);
            if (same_level_target != 0) {
                *score += abs(h - cell[v + 2]);
            } else {
                *score += abs(h - (cell[2] + v)) * 4;
            }
        }
        score++;
        cell += 4;
    }
    sort_neighbour_cells();
}

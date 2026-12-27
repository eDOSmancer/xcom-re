#include "game.h"

/*
 * @00028490: the eight neighbours of the cell (y, x), in the order N, NE, E,
 * SE, S, SW, W, NW. Each one is written to neighbour_cells as three shorts:
 * its y and x, then its direction number. A coordinate that is the limit of
 * the map (grid_height for y, grid_width for x) is written as -1.
 */
void set_neighbour_cells(short y, short x)
{
    /* (dy, dx) of each direction */
    short steps[16] = { -1, 0, -1, 1, 0, 1, 1, 1, 1, 0, 1, -1, 0, -1, -1, -1 };
    short *walk = steps;
    short *out = neighbour_cells;
    short dir;

    for (dir = 0; dir < 8; dir++) {
        *out = y + *walk++;
        if (*out == grid_height) {
            *out = -1;
        }
        out++;
        *out = x + *walk++;
        if (*out == grid_width) {
            *out = -1;
        }
        out++;
        *out++ = dir;
    }
}

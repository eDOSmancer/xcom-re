#include "game.h"

/*
 * @00028520: fills neighbour_cells with the cells round (y, x, z): the eight
 * neighbours on the same level, then the cell below and the cell above.
 * Each cell is four shorts: y, x, z and the ring number (0 to 7; 0 for the
 * cells below and above). A coordinate that leaves the grid is -1. Returns
 * a pointer to the last short written, which is zero.
 */
short *list_cell_neighbours(short y, short x, short z)
{
    /* the eight (dy, dx) steps round a cell, in order */
    short offsets[16] = {
        -1, 0, -1, 1, 0, 1, 1, 1,
        1, 0, 1, -1, 0, -1, -1, -1
    };
    short *step = offsets;
    short *out = neighbour_cells;
    short i;

    for (i = 0; i < 8; i++) {
        *out = y + *step++;
        if (*out == grid_height) {
            *out = -1;
        }
        out++;
        *out = x + *step++;
        if (*out == grid_width) {
            *out = -1;
        }
        out++;
        *out++ = z;
        *out++ = i;
    }

    /* the cell below */
    *out++ = y;
    *out++ = x;
    if (z == 0) {
        *out++ = -1;
    } else {
        *out++ = z - 1;
    }
    *out++ = 0;

    /* the cell above */
    *out++ = y;
    *out++ = x;
    if (z + 1 == grid_levels) {
        *out++ = -1;
    } else {
        *out++ = z + 1;
    }
    *out = 0;
    return out;
}

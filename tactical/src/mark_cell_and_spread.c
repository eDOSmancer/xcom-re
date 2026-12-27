#include "game.h"

/*
 * @000497c0: set bits 0 to 2 of the flag byte of cell (x, y, z), then call
 * walk_line for direction dir and for the next direction, which wraps
 * from 7 to 0. The range is passed on unchanged.
 */
void mark_cell_and_spread(short x, short y, short z, short dir, short range)
{
    short index;

    index = z * level_cells + y * grid_width + x;
    seemap[index] |= 7;
    walk_line(x, y, z, dir, range);
    dir++;
    if (dir == 8) {
        dir = 0;
    }
    walk_line(x, y, z, dir, range);
}

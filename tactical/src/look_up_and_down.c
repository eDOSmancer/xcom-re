#include "game.h"

#define DIRECTIONS 8
#define SEEN_BITS 7             /* the three view bits of a cell */

/*
 * @00049060: marks what a unit sees from the cell (x0, y0, z0) in the
 * directions dir (0 to 7) and dir + 1. It looks along its own level first.
 * Then it goes down and up again from the start, one cell along dir with each
 * level, and looks from every cell without a floor, until the way there is
 * blocked. steps holds the x and y step for each of the eight directions.
 */
void look_up_and_down(short x0, short y0, short z0, short dir, short range)
{
    short next_dir;
    short level;
    short x;
    short y;
    short z;
    short cell;
    short tile;
    short steps[DIRECTIONS * 2] = {
         0, -1,
         1, -1,
         1,  0,
         1,  1,
         0,  1,
        -1,  1,
        -1,  0,
        -1, -1
    };

    cell = z0 * level_cells + y0 * grid_width + x0;
    seemap[cell] |= SEEN_BITS;
    walk_line(x0, y0, z0, dir, range);
    next_dir = dir + 1;
    if (next_dir == DIRECTIONS) {
        next_dir = 0;
    }
    walk_line(x0, y0, z0, next_dir, range);
    x = x0;
    y = y0;
    z = z0;
    for (level = z0 - 1; level >= 0; level--) {
        x += steps[dir * 2];
        y += steps[dir * 2 + 1];
        if (x >= 0 && x < grid_width && y >= 0 && y < grid_height) {
            if (sight_step_open(x, y, z, 1, x - steps[dir * 2],
                    y - steps[dir * 2 + 1], 0) != 0) {
                z--;
                tile = cell_address(x, y, z)[0];
                if (mcd_records[tile].no_floor != 0) {
                    cell = z * level_cells + y * grid_width + x;
                    seemap[cell] |= SEEN_BITS;
                    walk_line(x, y, z, dir, range);
                    walk_line(x, y, z, next_dir, range);
                }
            } else {
                break;
            }
        }
    }
    x = x0;
    y = y0;
    z = z0;
    for (level = z0 + 1; level < grid_levels; level++) {
        x += steps[dir * 2];
        y += steps[dir * 2 + 1];
        if (x >= 0 && x < grid_width && y >= 0 && y < grid_height) {
            if (sight_step_open(x, y, z, 1, x - steps[dir * 2],
                    y - steps[dir * 2 + 1], 0) != 0) {
                tile = cell_address(x, y, z)[0];
                if (mcd_records[tile].no_floor != 0) {
                    z++;
                    cell = z * level_cells + y * grid_width + x;
                    seemap[cell] |= SEEN_BITS;
                    walk_line(x, y, z, dir, range);
                    walk_line(x, y, z, next_dir, range);
                }
            } else {
                break;
            }
        }
    }
}

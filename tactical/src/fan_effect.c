#include "game.h"

/*
 * @00020ff0: clears the grid, puts the window origin at (x - 20, y - 20),
 * stores a value into the cell (x, y, z) if it lies inside the grid, and
 * then calls trace_fan_lines for each of the 8 directions.
 */
void fan_effect(short x, short y, short z, short value, short arg_5,
        short arg_6)
{
    short window_y;
    short i;
    int *cell = (int *)grid_base;

    for (i = 0; i < 2500; i++) {
        *cell++ = 0;
    }
    DAT_00073a22 = 0;
    window_origin_x = x - 20;
    window_y = y - 20;
    window_origin_y = window_y;
    if (x >= 0 && x < grid_width && y >= 0 && y < grid_height &&
        z >= 0 && z < grid_levels) {
        *grid_cell_address(x, y, z) = value;
        spread_level_along_z(x, y, z);
    }
    for (i = 0; i < 8; i++) {
        trace_fan_lines(x, y, z, i, value, arg_5, arg_6);
    }
}

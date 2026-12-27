#include "game.h"

/*
 * @000464e0: sets the second point of the line from the cell (y, x, z):
 * 16 pixels per column and row, 24 per level, plus an offset to its
 * centre, and runs plan_ramp_to_point on it with the last argument 0. The
 * result of that call is returned.
 */
short set_second_point_and_run(short y, short x, short z)
{
    point_z = z * 24 + 23;
    point_x = x * 16 + 8;
    point_y = y * 16 + 8;
    return plan_ramp_to_point(y, x, z, 0);
}

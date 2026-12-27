#include "game.h"

/*
 * @00028470: set the origin used by the drawing code: view_y gets
 * y - 10, view_x gets x - 1, and view_z gets z unchanged.
 */
void set_origin(short y, short x, short z)
{
    y -= 10;
    x -= 1;
    view_y = y;
    view_x = x;
    view_z = z;
}

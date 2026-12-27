#include "game.h"

/* Field of the second block that the path routine writes; meaning unknown. */
#define PATH_FIELD 9

/*
 * @00042480: sets the two screen points of a path, from the cell (x, y)
 * and from the cell (x2, y2). The first point is moved by the pixel offset
 * of the direction offset_direction finds: a unit that takes four cells
 * (in_group) uses the offsets of the second table. Both tables hold (y, x)
 * pairs for the eight directions.
 */
short set_path_points(short x, short y, short x2, short y2)
{
    /* offsets of a small object, from DAT_00041648 */
    short small_offs[16] = {
        -1, 8, 2, 10, 5, 4, 5, -4, 3, -8, 1, -13, -4, -2, -3, 5
    };
    /* offsets of a large object, from DAT_00041668 */
    short big_offs[16] = {
        -7, 11, -1, 17, 5, 10, 9, 0, 5, -11, 0, -24, -8, -8, -9, 0
    };
    struct screen_point pt;
    short dir;

    pt = cell_to_screen(x, y);
    start_x = pt.x;
    start_y = pt.y;
    dir = offset_direction(y, x, y2, x2);
    if (current_entry->in_group != 0) {
        start_x = start_x + big_offs[2 * dir + 1];
        start_y = start_y + big_offs[2 * dir];
    } else {
        start_x = start_x + small_offs[2 * dir + 1];
        start_y = start_y + small_offs[2 * dir];
    }

    start_z = current_z;
    DAT_00073a2c = PATH_FIELD;
    pt = cell_to_screen(x2, y2);
    point_x = pt.x;
    point_y = pt.y;
    point_z = current_z;
    return trace_shot_path(0);
}

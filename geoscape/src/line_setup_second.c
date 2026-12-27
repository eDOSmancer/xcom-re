#include "game.h"

/*
 * @0002cb30: prepare the second line walk from (x0, y0) to (x1, y1).
 * Each axis gets a step of -1, 0 or 1. The error term starts at the longer
 * distance; twice the shorter one is taken off at each step and twice the
 * longer one added when the walk moves along the short axis.
 */
void line_setup_second(short x0, short y0, short x1, short y1)
{
    short dist_x;
    short dist_y;

    line2_step_y_hi = line2_step_x_hi = line2_step_y = line2_step_x = dist_x =
        0;
    dist_y = 0;
    if (x1 > x0) {
        dist_x = x1 - x0;
        line2_step_x = 1;
    }
    if (x0 > x1) {
        dist_x = x0 - x1;
        line2_step_x = -1;
    }
    if (y1 > y0) {
        dist_y = y1 - y0;
        line2_step_y = 1;
    }
    if (y0 > y1) {
        dist_y = y0 - y1;
        line2_step_y = -1;
    }
    line2_major2 = dist_x;
    if (dist_y <= dist_x) {
        line2_minor2 = dist_y;
        line2_step_x_hi = line2_step_x;
    } else {
        line2_major2 = dist_y;
        line2_minor2 = dist_x;
        line2_step_y_hi = line2_step_y;
    }
    line2_error = line2_major2;
    line2_minor2 *= 2;
    line2_major2 *= 2;
}

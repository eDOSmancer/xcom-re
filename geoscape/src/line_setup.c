#include "game.h"

/*
 * @0002ca00: prepare the line walk from (x0, y0) to (x1, y1).
 * Each axis gets a step of -1, 0 or 1. The error term starts at the longer
 * distance; twice the shorter one is taken off at each step and twice the
 * longer one added when the walk moves along the short axis.
 */
void line_setup(short x0, short y0, short x1, short y1)
{
    short dist_x;
    short dist_y;

    step_y_hi = step_x_hi = step_y_lo = step_x_lo = dist_x = 0;
    dist_y = 0;
    if (x1 > x0) {
        dist_x = x1 - x0;
        step_x_lo = 1;
    }
    if (x0 > x1) {
        dist_x = x0 - x1;
        step_x_lo = -1;
    }
    if (y1 > y0) {
        dist_y = y1 - y0;
        step_y_lo = 1;
    }
    if (y0 > y1) {
        dist_y = y0 - y1;
        step_y_lo = -1;
    }
    line_major2 = dist_x;
    if (dist_y <= dist_x) {
        line_minor2 = dist_y;
        step_x_hi = step_x_lo;
    } else {
        line_major2 = dist_y;
        line_minor2 = dist_x;
        step_y_hi = step_y_lo;
    }
    line_error = line_major2;
    line_minor2 *= 2;
    line_major2 *= 2;
}

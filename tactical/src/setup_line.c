#include "game.h"

/*
 * @0002e2d0: prepare the line walk from (x0, y0) to (x1, y1). Each axis
 * gets a step of -1, 0 or 1. The error term starts at the longer distance;
 * the steps used when it is positive are only set for the longer axis.
 * Both distances are doubled at the end, and the count of points is reset.
 */
void setup_line(short x0, short y0, short x1, short y1)
{
    short dist_x;
    short dist_y;

    dist_x = 0;
    dist_y = 0;
    line_step_x = 0;
    line_step_y = 0;
    DAT_0008d0f4 = 0;
    DAT_0008d0f2 = 0;
    if (x1 > x0) {
        dist_x = x1 - x0;
        line_step_x = 1;
    }
    if (x0 > x1) {
        dist_x = x0 - x1;
        line_step_x = -1;
    }
    if (y1 > y0) {
        dist_y = y1 - y0;
        line_step_y = 1;
    }
    if (y0 > y1) {
        dist_y = y0 - y1;
        line_step_y = -1;
    }
    if (dist_x >= dist_y) {
        line_major_dist = dist_x;
        line_minor_dist = dist_y;
        DAT_0008d0f4 = line_step_x;
    } else {
        line_major_dist = dist_y;
        line_minor_dist = dist_x;
        DAT_0008d0f2 = line_step_y;
    }
    line_error = line_major_dist;
    line_minor_dist *= 2;
    line_major_dist *= 2;
    line_points = 0;
}

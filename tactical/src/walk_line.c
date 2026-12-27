#include "game.h"

#define DIRECTIONS 8
#define STEPS_PER_DIR 4

/*
 * @00049840: walk the lines from (x0, y0) on level z that fill one eighth
 * of a circle: dir says which one. The shorter distance of the line grows
 * by 2 from one line to the next. sight_step_open gets every point inside the
 * map together with the point before it; a line ends after 2 * range + 1
 * points, at the edge of the map, or when that function returns 0.
 */
void walk_line(short x0, short y0, short z, short dir, short range)
{
    short x;
    /* the major and minor step while the error is positive, then the minor
     * and major step while it is not */
    short steps[DIRECTIONS * STEPS_PER_DIR] = {
         0, -1, -1, -1,
         0, -1,  1, -1,
         1,  0,  1, -1,
         1,  0,  1,  1,
         0,  1,  1,  1,
         0,  1, -1,  1,
        -1,  0, -1,  1,
        -1,  0, -1, -1
    };
    short y;
    short prev_y;
    short go_on;
    short n;            /* index of the first number of dir in steps */
    short prev_x;
    short *step;

    n = dir * STEPS_PER_DIR;
    step = &steps[n];
    DAT_0008d0f4 = step[0];
    DAT_0008d0f2 = step[1];
    line_step_x = step[2];
    line_step_y = step[3];
    line_major_dist = ramp_count_max = range * 2;
    for (line_minor_dist = 0; line_minor_dist < range * 2 + 1;
            line_minor_dist += 2) {
        x = x0;
        y = y0;
        go_on = 1;
        line_points = 0;
        line_error = range;
        while (line_points < range * 2 + 1 && go_on != 0) {
            prev_x = x;
            prev_y = y;
            step_line(&x, &y);
            if (x < 0 || y < 0 || x >= grid_width || y >= grid_height) {
                break;
            }
            go_on = sight_step_open(x, y, z, go_on, prev_x, prev_y, 1);
        }
    }
}

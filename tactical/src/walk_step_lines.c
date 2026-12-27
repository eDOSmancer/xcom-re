#include "game.h"

#define DIRECTIONS 8
#define STEPS_PER_DIR 4
#define STEEP_LINES_END 11      /* lines that climb faster than they go out */
#define FLAT_LINES_START 12
#define FLAT_LINES_END 61
#define STEEP_COUNT 10
#define SEEN_BITS 7             /* set in the map of seen cells */

/*
 * @0004aa80: walk the lines from (x0, y0, z0) that fill one eighth of the
 * space above or below: dir says which eighth of the circle, step_dir
 * whether the lines go up or down. The first pass has the lines that change
 * level faster than they go out, the second pass the flatter ones; in both,
 * the shorter distance grows by 2 from one line to the next, as in
 * walk_line. sight_step_open gets every point inside the map together with the
 * point before it; a line ends after 2 * range + 1 points, at the edge of
 * the map, when the way to the next level is blocked, or when that function
 * returns 0. While DAT_000723d0 is set, the first pass does not step to a
 * neighbour cell, it only marks the cell it is in.
 */
void walk_step_lines(short x0, short y0, short z0, short dir, short range,
        short step_dir)
{
    short x;
    short z;
    short index;                /* of a cell in seemap */
    short prev_x;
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
    short go_on;
    short prev_y;
    short y;
    short *step;
    short row;

    row = dir * STEPS_PER_DIR;
    step = &steps[row];
    DAT_0008d0f4 = step[0];
    DAT_0008d0f2 = step[1];
    line_step_x = step[2];
    line_step_y = step[3];
    ramp_count_max = STEEP_COUNT;
    line_major_dist = range * 2;
    ramp_direction = step_dir;
    level_direction = step_dir;
    major_is_longer = 0;
    for (ramp_count_min = 0; ramp_count_min < STEEP_LINES_END;
            ramp_count_min += 2) {
        for (line_minor_dist = 0; line_minor_dist < range * 2 + 1;
                line_minor_dist += 2) {
            ramp_countdown = STEEP_COUNT / 2;
            x = x0;
            y = y0;
            go_on = 1;
            z = z0;
            line_error = range;
            line_points = 0;
            while (line_points < range * 2 + 1 && go_on != 0) {
                if (step_z_and_test_cell(&z, x, y) == 0) {
                    break;
                }
                if (x < 0 || y < 0 || x == grid_width || y == grid_height
                        || z < 0 || z == grid_levels) {
                    break;
                }
                if (DAT_000723d0 != 0) {
                    index = z * level_cells + y * grid_width + x;
                    seemap[index] |= SEEN_BITS;
                } else {
                    prev_x = x;
                    prev_y = y;
                    step_line(&x, &y);
                    go_on = sight_step_open(x, y, z, go_on, prev_x, prev_y, 1);
                }
            }
        }
    }

    ramp_count_min = STEEP_COUNT;
    level_direction = step_dir;
    ramp_direction = 0;
    major_is_longer = 1;
    for (ramp_count_max = FLAT_LINES_START; ramp_count_max < FLAT_LINES_END;
            ramp_count_max += 2) {
        for (line_minor_dist = 0; line_minor_dist < range * 2 + 1;
                line_minor_dist += 2) {
            ramp_countdown = ramp_count_max / 2;
            x = x0;
            y = y0;
            line_points = 0;
            z = z0;
            line_error = range;
            go_on = 1;
            while (line_points < range * 2 + 1 && go_on != 0) {
                if (step_z_and_test_cell(&z, x, y) == 0) {
                    break;
                }
                prev_x = x;
                prev_y = y;
                step_line(&x, &y);
                if (x < 0 || y < 0 || x == grid_width || y == grid_height
                        || z < 0 || z == grid_levels) {
                    break;
                }
                go_on = sight_step_open(x, y, z, go_on, prev_x, prev_y, 1);
            }
        }
    }
}

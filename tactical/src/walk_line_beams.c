#include "game.h"

#define DIRECTIONS 8
#define STEPS_PER_DIR 4
#define BEAMS 7                 /* beams that follow one line */
#define DOWN_BEAMS 4            /* the first ones lose levels, the rest gain */

/*
 * @000493f0: walk the lines from (x0, y0, z) that fill one eighth of a
 * circle, as walk_line does (dir says which one), with seven beams at once on
 * each line. The first four beams go down a level (towards 0), the other
 * three up, whenever their counter runs out; the counter loses 0, 2, 4, ...
 * at each point and is filled up again with 2 * range. A beam ends when it
 * leaves the levels at 0 or grid_levels, when the floor between two levels
 * is closed, or when sight_step_open returns 0. A line ends after
 * 2 * range + 1 points or at the edge of the map.
 */
void walk_line_beams(short x0, short y0, short z, short dir, short range)
{
    unsigned char *cell;
    short *counter;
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
    struct mcd_rec *rec;
    short *step;
    short alives[BEAMS];
    short index;                /* of a number in steps, then of a tile */
    short x;
    short *alive;
    short y;
    short *level;
    short prev_y = 0;           /* the start value is inferred */
    short k;
    short prev_x;
    short n;                    /* counts beams, then a tile */
    short levels[BEAMS];
    short counters[BEAMS];

    level = levels;
    alive = alives;
    counter = counters;
    index = dir * STEPS_PER_DIR;
    step = &steps[index];
    DAT_0008d0f4 = step[0];
    DAT_0008d0f2 = step[1];
    line_step_x = step[2];
    line_step_y = step[3];
    line_major_dist = ramp_count_max = range * 2;
    for (line_minor_dist = 0; line_minor_dist < range * 2 + 1;
            line_minor_dist += 2) {
        x = x0;
        y = y0;
        line_error = range;
        for (n = 0; n < BEAMS; n++) {
            level[n] = z;
            counter[n] = range;
            alive[n] = 1;
        }
        line_points = 0;
        while (line_points < range * 2 + 1) {
            prev_x = x;
            prev_y = y;
            step_line(&x, &y);
            if (x < 0 || y < 0 || x == grid_width || y == grid_height) {
                break;
            }
            for (k = 0, ramp_count_min = 0; k < DOWN_BEAMS;
                    k++, ramp_count_min += 2) {
                if (alive[k] != 0) {
                    counter[k] -= ramp_count_min;
                    if (counter[k] <= 0) {
                        counter[k] += ramp_count_max;
                        level[k]--;
                        if (level[k] < 0) {
                            alive[k] = 0;
                        } else if (level[k] < grid_levels) {
                            cell = cell_address(prev_x,
                                    prev_y, level[k]);
                            index = cell[0];
                            rec = &mcd_records[index];
                            if (rec->no_floor == 0) {
                                alive[k] = 0;
                            }
                        }
                    }
                    if (level[k] < grid_levels) {
                        alive[k] = sight_step_open(x, y, level[k], alive[k],
                                prev_x, prev_y, 1);
                    }
                }
            }
            for (k = DOWN_BEAMS, ramp_count_min = 0; k < BEAMS;
                    k++, ramp_count_min += 2) {
                if (alive[k] != 0) {
                    counter[k] -= ramp_count_min;
                    if (counter[k] <= 0) {
                        counter[k] += ramp_count_max;
                        level[k]++;
                        if (level[k] >= grid_levels) {
                            alive[k] = 0;
                        } else if (level[k] - 1 >= 0
                                && level[k] - 1 < grid_levels) {
                            cell = cell_address(prev_x,
                                    prev_y, level[k] - 1);
                            n = cell[0];
                            rec = &mcd_records[n];
                            if (rec->no_floor == 0) {
                                alive[k] = 0;
                            }
                        }
                    }
                    if (level[k] >= 0) {
                        alive[k] = sight_step_open(x, y, level[k], alive[k],
                                prev_x, prev_y, 1);
                    }
                }
            }
        }
    }
}

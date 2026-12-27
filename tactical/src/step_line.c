#include "game.h"

#define DIM_STEP 10  /* loss of level per cell while effect_playing is set */

/*
 * @0002e3a0: one step of the line stepper. The error term line_error
 * drops by the minor step count; while it stays positive the major
 * coordinate moves by DAT_0008d0f4 and the minor by DAT_0008d0f2,
 * otherwise the error gets the major step count back and the moves are
 * line_step_x and line_step_y. line_points counts the points, 2 or 3
 * per step. Which screen axis is which is not known.
 */
void step_line(short *major, short *minor)
{
    line_error -= line_minor_dist;
    if (line_error > 0) {
        *major += DAT_0008d0f4;
        *minor = DAT_0008d0f2 + *minor;
        line_points += 2;
    } else {
        line_error += line_major_dist;
        *major += line_step_x;
        *minor = line_step_y + *minor;
        line_points += 3;
    }
}


/*
 * @0002e420: walk a fan of lines from (x, y) on level z in direction dir and
 * spread a level along each of them. The level starts at strength and falls
 * by one (by DIM_STEP when effect_playing is set) for every `spacing` points
 * travelled. A line ends after 2 * count + 1 points, at the edge of the map
 * or when its level reaches 0. line_minor_dist selects the line of the fan.
 */
void trace_fan_lines(short x, short y, short z, short dir,
                     short strength, short spacing, short count)
{
    short line_y;
    short travelled;
    short prev_y;
    unsigned char level;
    short *steps;
    short line_x;
    short points;
    short prev_x;
    short first;
    short passed;

    first = dir * 4;
    steps = &fan_steps[first];
    DAT_0008d0f4 = steps[0];
    DAT_0008d0f2 = steps[1];
    line_step_x = steps[2];
    line_step_y = steps[3];
    line_major_dist = count * 2;
    for (line_minor_dist = 0; line_minor_dist < count * 2 + 1;
            line_minor_dist += 2) {
        line_x = x;
        line_y = y;
        line_error = count;
        line_points = 0;
        travelled = 0;
        level = strength;
        while (line_points < 2 * count + 1) {
            prev_x = line_x;
            prev_y = line_y;
            points = line_points;
            step_line(&line_x, &line_y);
            if (line_x < 0 || line_y < 0
                    || line_x >= grid_width || line_y >= grid_height) {
                break;
            }
            passed = line_points - points;
            travelled += passed;
            while (travelled >= spacing) {
                travelled -= spacing;
                if (effect_playing != 0) {
                    if (level < DIM_STEP) {
                        level = 0;
                    } else {
                        level -= DIM_STEP;
                    }
                } else {
                    level--;
                    if (level == 0) {
                        break;
                    }
                }
            }
            if (effect_playing != 0) {
                level = blast_through_cell(line_x, line_y, z, level,
                                           prev_x, prev_y);
            } else {
                level = pass_light_to_cell(line_x, line_y, z, level, dir,
                                     prev_x, prev_y);
            }
            if (effect_playing != 0) {
                spread_level_along_z(line_x, line_y, z);
            } else {
                spread_level_column(line_x, line_y, z);
            }
            if (level == 0) {
                break;
            }
        }
    }
}

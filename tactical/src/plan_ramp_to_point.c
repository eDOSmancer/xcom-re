#include <stdlib.h>
#include "game.h"

/*
 * @00046520: plans the ramp line from (start_x, start_y) to
 * (point_x, point_y): its length is the longer side. Fails with code 12 when
 * the line has no length and with 11 when count_ramp_steps finds fewer steps
 * than the length. Otherwise tries bisect_ramp_to_target, then
 * search_ramp_to_target, and on success takes over the step of the result.
 * step_result gets 12 when both fail. Returns the result.
 */
short plan_ramp_to_point(short a, short b, short c, short d)
{
    short result = 0;
    short steps;

    if (abs(start_x - point_x) > abs(start_y - point_y)) {
        ramp_distance = abs(start_x - point_x);
    } else {
        ramp_distance = abs(start_y - point_y);
    }
    if (ramp_distance == 0) {
        step_result = 12;
    } else {
        steps = point_z - start_z;
        if (count_ramp_steps(steps) >= ramp_distance) {
            result = bisect_ramp_to_target(a, b, c, steps, d);
            if (result == 0) {
                result = search_ramp_to_target(a, b, c, steps, d);
            }
            if (result != 0) {
                level_direction = next_level_dir;
                set_ramp_counts(ramp_levels, ramp_distance);
                ramp_step = 0;
            } else {
                step_result = 12;
            }
        } else {
            step_result = 11;
        }
    }
    return result;
}

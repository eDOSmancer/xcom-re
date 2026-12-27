#include "game.h"

/*
 * @00046b60: resets the step globals and the levels (100 and 50), then
 * advances a ramp value with advance_ramp until it passes limit. Counts
 * the passes where DAT_000723d0 is clear or major_is_longer is set. Returns
 * that count, or 0 when the limit was never reached.
 */
short count_ramp_steps(short limit)
{
    short never_moved = 1;
    short count = 0;
    short found = 0;
    short ramp = 0;
    short old;

    ramp_step = 0;
    level_direction = -1;
    ramp_direction = -1;
    major_is_longer = 0;
    ramp_count_max = 100;
    ramp_count_min = 100;
    ramp_level = 100;
    ramp_full = 100;
    ramp_value = 100;
    ramp_countdown = 50;
    ramp_error = 50;
    while (never_moved != 0 || limit >= ramp) {
        old = ramp;
        advance_ramp(&ramp);
        if (old < ramp) {
            never_moved = 0;
        }
        if (DAT_000723d0 == 0 || major_is_longer != 0) {
            count++;
        }
        if (limit >= ramp) {
            found = 1;
        }
    }
    if (found == 0) {
        count = 0;
    }
    return count;
}

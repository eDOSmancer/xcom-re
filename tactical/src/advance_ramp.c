#include <stdlib.h>
#include "game.h"

#define STEPS_PER_LEVEL 8 /* calls of advance_ramp per update of the level */
#define PERCENT 100 /* the level runs from 0 to PERCENT */
#define RATE_SCALE 50 /* scale of the rate; its meaning is not known */

/*
 * @00025870: moves *value by the current step on every call. Every
 * STEPS_PER_LEVEL-th call the level ramp_level (0 to PERCENT) moves by
 * ramp_rate * RATE_SCALE / unit_load_limit, bounces at 0 and PERCENT and
 * may change the step direction. ramp_value then gets the level times
 * ramp_full, as a percentage, rounded.
 */
void advance_ramp(short *value)
{
    ramp_countdown -= ramp_count_min;
    if (ramp_countdown > 0) {
        DAT_000723d0 = 1;
    } else {
        ramp_countdown += ramp_count_max;
        DAT_000723d0 = 0;
    }

    ramp_error -= ramp_value;
    if (ramp_error > 0) {
        *value += ramp_direction;
    } else {
        ramp_error += ramp_full;
        *value += level_direction;
    }

    ramp_step++;
    if (ramp_step == STEPS_PER_LEVEL) {
        ramp_step = 0;
        if (ramp_direction == -1) {
            ramp_level += (ramp_rate * RATE_SCALE) / unit_load_limit;
            if (ramp_level >= PERCENT) {
                ramp_level = PERCENT - (ramp_level - PERCENT);
                if (ramp_level < 0) {
                    ramp_level = 0;
                }
                ramp_direction = 0;
            }
        } else if (ramp_direction == 0 && level_direction == -1) {
            ramp_level -= (ramp_rate * RATE_SCALE) / unit_load_limit;
            if (ramp_level <= 0) {
                ramp_level = abs(ramp_level);
                if (ramp_level > PERCENT) {
                    ramp_level = PERCENT;
                }
                level_direction = 1;
            }
        } else if (ramp_direction == 0 && level_direction == 1) {
            ramp_level += (ramp_rate * RATE_SCALE) / unit_load_limit;
            if (ramp_level >= PERCENT) {
                ramp_level = PERCENT - (ramp_level - PERCENT);
                if (ramp_level < 0) {
                    ramp_level = 0;
                }
                ramp_direction = 1;
            }
        } else {
            ramp_level -= (ramp_rate * RATE_SCALE) / unit_load_limit;
            if (ramp_level <= 0) {
                ramp_level = 0;
                ramp_count_min = 0;
                major_is_longer = 0;
            }
        }
        ramp_value = ramp_full * ramp_level / PERCENT;
        if (ramp_full * ramp_level % PERCENT > PERCENT / 2) {
            ramp_value++;
        }
    }
}

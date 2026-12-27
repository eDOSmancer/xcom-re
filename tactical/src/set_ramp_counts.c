#include "game.h"

#define LEVEL_SCALE 100  /* ramp_level is in hundredths */

/*
 * @00046c90: sets up the ramp counts for a line that moves `levels` levels
 * over `distance` steps. The larger one becomes the major count, the smaller
 * one the minor count, and both are doubled. ramp_direction takes the
 * direction of the level when the levels are the major side; otherwise
 * major_is_longer is set. ramp_level is the slope in hundredths.
 */
void set_ramp_counts(short levels, short distance)
{
    ramp_direction = 0;
    major_is_longer = 0;
    if (levels >= distance) {
        ramp_count_max = levels;
        ramp_count_min = distance;
        ramp_direction = level_direction;
    } else {
        ramp_count_max = distance;
        ramp_count_min = levels;
        major_is_longer = 1;
    }
    ramp_countdown = ramp_count_max;
    ramp_count_max *= 2;
    ramp_count_min *= 2;
    ramp_full = ramp_count_max;
    ramp_value = ramp_count_min;
    ramp_error = ramp_countdown;
    ramp_level = ramp_value * LEVEL_SCALE / ramp_full;
}

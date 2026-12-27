#include "game.h"

/*
 * @00023750: count ramp_countdown down by ramp_count_min. While it stays above
 * zero, move *pos by the step ramp_direction and set DAT_000723d0 to 1. When
 * it
 * runs out, reload it from ramp_count_max, move *pos by level_direction and
 * clear DAT_000723d0.
 */
void advance_timed_step(short *pos)
{
    ramp_countdown -= ramp_count_min;
    if (ramp_countdown > 0) {
        *pos += ramp_direction;
        DAT_000723d0 = 1;
    } else {
        ramp_countdown += ramp_count_max;
        *pos += level_direction;
        DAT_000723d0 = 0;
    }
}

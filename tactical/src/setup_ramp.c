#include <stdlib.h>
#include "game.h"

/*
 * @0004a980: sets up the ramp for the segment from (x0, y0) to (x1, y1)
 * and for the level that goes from `from` to `to`. The major count is
 * the longer side of the segment; the minor count is the distance between
 * the two levels. Both are doubled at the end. ramp_direction and
 * level_direction hold the direction of the level, major_is_longer says
 * whether the major side is the longer one.
 */
void setup_ramp(short x0, short y0, short from, short x1, short y1,
                short to)
{
    short major;
    short minor = 0;

    level_direction = 0;
    ramp_direction = 0;
    major_is_longer = 0;
    if (abs(x0 - x1) > abs(y0 - y1)) {
        major = abs(x0 - x1);
    } else {
        major = abs(y0 - y1);
    }
    if (from < to) {
        minor = to - from;
        level_direction = 1;
    }
    if (from > to) {
        minor = from - to;
        level_direction = -1;
    }
    if (major <= minor) {
        ramp_count_min = major;
        ramp_count_max = minor;
        ramp_direction = level_direction;
    } else {
        ramp_count_max = major;
        ramp_count_min = minor;
        major_is_longer = 1;
    }
    ramp_countdown = ramp_count_max;
    ramp_count_max = ramp_count_max * 2;
    ramp_count_min = ramp_count_min * 2;
}

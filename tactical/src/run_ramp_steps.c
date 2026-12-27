#include "game.h"

/* Value of the ramp when it has run out of steps (meaning not known). */
#define RAMP_END_VALUE 32000

/*
 * @00046c30: run the ramp for up to steps calls of advance_ramp. The step
 * count goes down on every call, except while DAT_000723d0 is set and
 * major_is_longer is clear. Returns the value the ramp advanced, or
 * RAMP_END_VALUE when the ramp ends first.
 */
short run_ramp_steps(short steps)
{
    short value;

    ramp_step = value = 0;
    while (steps != 0) {
        if (ramp_direction == 1 && ramp_count_min == 0) {
            value = RAMP_END_VALUE;
            break;
        }
        advance_ramp(&value);
        if (DAT_000723d0 == 0 || major_is_longer != 0) {
            steps--;
        }
    }
    return value;
}

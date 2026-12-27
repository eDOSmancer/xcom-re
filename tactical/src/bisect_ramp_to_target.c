#include "game.h"

/*
 * @00046960: bisect ramp_levels between 0 and ramp_distance until
 * run_ramp_steps gives `target`, the direction (next_level_dir) being the
 * sign of the first answer against the target. Then draw once with the
 * result and return 1 if the cursor ended on (y, x, z) while hit_terrain or
 * hit_unit is set. The fifth argument is not used.
 */
short bisect_ramp_to_target(short y, short x, short z, short target,
                            short arg_5)
{
    short lo;
    short hi;
    short steps;
    short result = 0;

    level_direction = -1;
    set_ramp_counts(0, ramp_distance);
    steps = run_ramp_steps(ramp_distance);
    if (steps < target) {
        next_level_dir = 1;
    } else {
        next_level_dir = -1;
    }
    hi = ramp_distance;
    ramp_levels = ramp_distance / 2;
    lo = 0;
    ramp_attempts = 0;
    do {
        level_direction = next_level_dir;
        ramp_attempts++;
        set_ramp_counts(ramp_levels, ramp_distance);
        steps = run_ramp_steps(ramp_distance);
        if (ramp_levels == lo || ramp_levels == hi) {
            break;
        }
        if (steps > target) {
            if (next_level_dir == -1) {
                lo = ramp_levels;
                ramp_levels = (hi + ramp_levels) / 2
                    + (hi + ramp_levels) % 2;
            } else {
                hi = ramp_levels;
                ramp_levels = (lo + ramp_levels) / 2
                    + (lo + ramp_levels) % 2;
            }
        } else if (steps < target) {
            if (next_level_dir == -1) {
                hi = ramp_levels;
                ramp_levels = (lo + ramp_levels) / 2
                    + (lo + ramp_levels) % 2;
            } else {
                lo = ramp_levels;
                ramp_levels = (hi + ramp_levels) / 2
                    + (hi + ramp_levels) % 2;
            }
        }
    } while (steps != target);
    level_direction = next_level_dir;
    set_ramp_counts(ramp_levels, ramp_distance);
    ramp_step = 0;
    trace_shot_path(0);
    step_cursor_towards_last();
    if (y == cursor_y && x == cursor_x && z == cursor_z
            && (hit_terrain != 0 || hit_unit != 0)) {
        result = 1;
    }
    return result;
}

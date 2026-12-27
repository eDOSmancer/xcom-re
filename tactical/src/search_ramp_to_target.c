#include "game.h"

#define LEVEL_SCALE 100         /* the slope is in hundredths */
#define SLOPE_STEP 10
#define RAMP_END_VALUE 32000    /* from run_ramp_steps: no more steps */
#define MIN_TRIES 2
#define MAX_TRIES 5

/*
 * @00046660: looks for a ramp of ramp_distance steps that ends on level
 * `target`. The number of level steps, ramp_levels, follows from a slope
 * that is lowered by tenths and then raised by hundredths until
 * run_ramp_steps gives the target. A shot along the ramp must end with the
 * cursor on (y, x, z) and with hit_terrain or hit_unit set; after a
 * first hit, or a miss, unit_load_limit is halved or quartered (raised again
 * while the ramp gets too few steps) and the search runs again, 2 to 5 times.
 * The best hit is put back if the last try missed. Returns 1 for a hit. The
 * fifth argument is not used. The names of the locals are inferred.
 */
short search_ramp_to_target(short y, short x, short z, short target,
        short arg_5)
{
    short result = 0;
    short best_limit;
    short steps;
    unsigned int slope;
    short best_result;
    short limit;
    unsigned int levels;
    short value;
    short best_levels = -1;
    short direction = 0;
    short tries = 0;

    do {
        next_level_dir = -1;
        slope = LEVEL_SCALE;
        ramp_levels = ramp_distance;
        count_ramp_steps(target);
        ramp_attempts = 0;
        do {
            level_direction = next_level_dir;
            ramp_attempts++;
            set_ramp_counts(ramp_levels, ramp_distance);
            value = run_ramp_steps(ramp_distance);
            if (value == RAMP_END_VALUE) {
                break;
            }
            if (value < target) {
                if (direction == 0) {
                    slope -= SLOPE_STEP;
                    if (slope <= 0) {
                        break;
                    }
                    levels = ramp_distance * LEVEL_SCALE;
                    ramp_levels = levels / slope;
                } else {
                    ramp_levels++;
                    direction = 2;
                }
            } else if (value > target) {
                if (direction == 2) {
                    break;
                }
                if (slope >= LEVEL_SCALE) {
                    break;
                }
                slope++;
                levels = ramp_distance * LEVEL_SCALE;
                levels /= slope;
                ramp_levels = levels;
                direction = 1;
            }
        } while (target != value);
        level_direction = next_level_dir;
        set_ramp_counts(ramp_levels, ramp_distance);
        ramp_step = 0;
        trace_shot_path(0);
        step_cursor_towards_last();
        if (y == cursor_y && x == cursor_x && z == cursor_z
                && (hit_unit != 0 || hit_terrain != 0)) {
            result = 1;
        }
        if (result != 0) {
            best_levels = ramp_levels;
            best_limit = unit_load_limit;
            best_result = result;
        }
        if ((tries == 0 && result != 0) || result == 0) {
            limit = unit_load_limit;
            if (result != 0) {
                unit_load_limit = limit / 2 + limit % 2;
            } else {
                unit_load_limit = limit / 4;
                if (unit_load_limit == 0) {
                    unit_load_limit = 1;
                }
            }
            do {
                steps = count_ramp_steps(target);
                if (steps < ramp_distance) {
                    unit_load_limit = (limit + unit_load_limit) / 2
                            + (limit + unit_load_limit) % 2;
                }
            } while (steps < ramp_distance);
            if (unit_load_limit == limit) {
                break;
            }
        }
        tries++;
    } while (tries < MIN_TRIES
            || (cursor_tile_type == -1 && tries < MAX_TRIES)
            || (best_levels == -1 && tries < MAX_TRIES));
    if (best_levels != -1 && result == 0) {
        ramp_levels = best_levels;
        result = best_result;
        unit_load_limit = best_limit;
    }
    return result;
}

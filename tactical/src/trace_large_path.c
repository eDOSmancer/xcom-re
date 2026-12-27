#include "game.h"

#define MAX_STEPS 50

/*
 * @0003d590: traces a straight walk of a large unit, which covers two by two
 * cells, and appends its steps to the path that ends at DAT_0008d534
 * (path_length steps). Works like trace_path, but each step is checked with
 * test_entry_cell for all four cells (self points to their four entries),
 * and test_wall_below must find nothing either. A step takes the last action
 * code that one of the four checks gives, unless the step before has one.
 * Returns the cost of all steps and moves the end of the path, or returns 0
 * and leaves the path alone if the target is not reached.
 */
short trace_large_path(short start_y, short start_x, short start_z,
        short end_y, short end_x, short end_z, struct entry14 *self)
{
    short result;
    short y;
    short climb;
    short old_y = 0;    /* start value inferred */
    short blocked;
    short old_x;
    unsigned char count;
    short direction;
    short x;
    short z;
    struct path_step *step;
    short cost;
    short old_z;

    y = start_y;
    step = (struct path_step *)DAT_0008d534 + 1;
    result = 0;
    cost = 0;
    x = start_x;
    z = start_z;
    count = path_length;
    climb = 0;
    setup_line(start_x, start_y, end_x, end_y);
    while (x != end_x || y != end_y || z != end_z) {
        old_x = x;
        old_y = y;
        old_z = z;
        if (y == end_y && x == end_x && z != end_z) {
            if (z < end_z) {
                z++;
            } else {
                z--;
            }
        } else {
            step_line(&x, &y);
        }
        direction = offset_direction(old_y, old_x, y, x);
        step->action = 0;
        blocked = test_entry_cell(old_y, old_x, old_z, direction, y, x, z,
                self);
        if (DAT_000726bc != 0) {
            step->action = DAT_000726bc;
        }
        if (blocked != 0) {
            break;
        }
        blocked = test_entry_cell(old_y + 1, old_x, old_z, direction, y + 1,
                x, z, self + 1);
        if (DAT_000726bc != 0) {
            step->action = DAT_000726bc;
        }
        if (blocked != 0) {
            break;
        }
        blocked = test_entry_cell(old_y, old_x + 1, old_z, direction, y,
                x + 1, z, self + 2);
        if (DAT_000726bc != 0) {
            step->action = DAT_000726bc;
        }
        if (blocked != 0) {
            break;
        }
        blocked = test_entry_cell(old_y + 1, old_x + 1, old_z, direction,
                y + 1, x + 1, z, self + 3);
        if (DAT_000726bc != 0) {
            step->action = DAT_000726bc;
        }
        if (blocked != 0) {
            break;
        }
        if (test_wall_below(y, x, z, self) != 0) {
            break;
        }
        if (++count >= MAX_STEPS) {
            break;
        }
        step->y = y;
        step->x = x;
        step->level = z;
        step->direction = direction;
        step->cost = step_cost;
        cost += step_cost;
        if (step[-1].action != 0) {
            step->action = 0;
        }
        if (same_level_target == 0 || DAT_00073a46 != 0) {
            climb = count_floorless_above(old_x, old_y, old_z, x, y, z);
            z = z + climb;
        }
        if (x == end_x && y == end_y && (z == end_z || z - climb == end_z)) {
            result = 1;
            break;
        }
        step++;
    }
    if (result != 0) {
        path_length = count;
        DAT_0008d534 = (unsigned char *)step;
        result = cost;
    }
    return result;
}

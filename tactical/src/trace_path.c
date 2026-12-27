#include "game.h"

#define MAX_STEPS 50
#define STEP_BYTES 6

/*
 * @0003b780: traces a straight walk from the start cell to the end cell and
 * appends its steps to the path that ends at DAT_0008d534 (path_length
 * steps). Each step takes the next cell of the line, or, straight above or
 * below the end, the next level. The step is checked with test_entry_cell;
 * its record holds the cell reached (y, x, level), the direction, the cost
 * and DAT_000726bc. When floors are missing between the two cells, the
 * level is corrected by what count_floorless_above counts. Returns the cost of
 * all steps and moves the end of the path, or returns 0 and leaves the path
 * alone if a step is blocked, leaves the map or makes the path too long.
 */
short trace_path(short start_y, short start_x, short start_z, short end_y,
        short end_x, short end_z, struct entry14 *self)
{
    short y;
    short z;
    short x;
    unsigned char count;
    short direction;
    short old_y;
    short climb;
    short cost;
    short old_z;
    short result;
    unsigned char *step;
    short old_x;

    y = start_y;
    step = DAT_0008d534 + STEP_BYTES;
    result = 0;
    cost = 0;
    x = start_x;
    z = start_z;
    count = path_length;
    setup_line(start_x, start_y, end_x, end_y);
    while (x != end_x || y != end_y || z != end_z) {
        old_x = x;
        old_y = y;
        old_z = z;
        climb = 0;
        if (y == end_y && x == end_x && z != end_z) {
            if (z < end_z) {
                z++;
            } else {
                z--;
            }
            if (z < 0 || z >= grid_levels) {
                result = 0;
                break;
            }
        } else {
            step_line(&x, &y);
        }
        direction = offset_direction(old_y, old_x, y, x);
        if (test_entry_cell(old_y, old_x, old_z, direction, y, x, z, self)
                != 0) {
            break;
        }
        if (++count >= MAX_STEPS) {
            break;
        }
        step[0] = y;
        step[1] = x;
        step[2] = z;
        step[3] = direction;
        step[4] = step_cost;
        cost += step_cost;
        step[5] = DAT_000726bc;
        if (same_level_target == 0 || DAT_00073a46 != 0) {
            climb = count_floorless_above(old_x, old_y, old_z, x, y, z);
            z += climb;
        }
        if (x == end_x && y == end_y && (z == end_z || z - climb == end_z)) {
            result = 1;
            break;
        }
        step += STEP_BYTES;
    }
    if (result != 0) {
        result = cost;
        DAT_0008d534 = step;
        path_length = count;
    }
    return result;
}

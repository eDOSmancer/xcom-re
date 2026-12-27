#include "game.h"

/*
 * @0004a890: moves the z of a moving object one step (*zp), the step being
 * ramp_direction while the countdown ramp_countdown is above zero and
 * level_direction when it is not; the countdown is paced by ramp_count_min and
 * reloaded from ramp_count_max. A zero step gives 1 at once. Otherwise the
 * result is 1 if the cell at (x, y, z) has its no_floor byte set, 0 if z is
 * off the grid or the cell is not flagged.
 */
short step_z_and_test_cell(short *zp, short x, short y)
{
    short moved;
    unsigned char *cell;
    struct mcd_rec *rec;

    moved = 0;
    ramp_countdown = ramp_countdown - ramp_count_min;
    if (ramp_countdown > 0) {
        *zp = *zp + ramp_direction;
        if (ramp_direction == 0) {
            moved = 1;
        }
        DAT_000723d0 = 1;
    } else {
        ramp_countdown = ramp_countdown + ramp_count_max;
        *zp = *zp + level_direction;
        if (level_direction == 0) {
            moved = 1;
        }
        DAT_000723d0 = 0;
    }
    if (moved == 0 && *zp >= 0 && *zp < grid_levels) {
        if (level_direction == -1 || ramp_direction == -1) {
            cell = cell_address(x, y, *zp);
        } else {
            cell = cell_address(x, y, *zp - 1);
        }
        rec = &mcd_records[cell[0]];
        if (rec->no_floor == 0) {
            moved = 0;
        } else {
            moved = 1;
        }
    }
    return moved;
}

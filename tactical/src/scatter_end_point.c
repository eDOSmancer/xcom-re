#include <stdlib.h>
#include "game.h"

/* The original has abs expanded in place. */
#pragma intrinsic(abs)
#define GAP(a, b) abs((a) - (b))

/*
 * @00023910: let a shot miss: move the end of the line (point_x, point_y,
 * point_z) by a random amount. A roll of 0 to 99 is compared with the
 * accuracy shot_accuracy; the amount grows with the difference and with the
 * length of the line from (start_x, start_y, start_z), roughly estimated.
 */
void scatter_end_point(void)
{
    short flat;
    short length;
    short gap_z;
    short roll;
    short spread;
    short spread_x;
    short spread_y;

    /* longer side plus half the shorter one, first in the plane */
    if (GAP(point_x, start_x) / 2 > GAP(point_y, start_y)) {
        flat = (GAP(point_x, start_x) + GAP(point_y, start_y)) / 2;
    } else {
        flat = (GAP(point_x, start_x) / 2 + GAP(point_y, start_y) * 2) / 2;
    }
    gap_z = GAP(point_z, start_z);
    if (flat > gap_z) {
        length = (flat * 2 + gap_z) / 2;
    } else {
        length = (flat + gap_z * 2) / 2;
    }
    roll = random_upto(100);
    if (roll < shot_accuracy) {
        roll = roll + 10 - shot_accuracy;
        if (roll < 0) {
            roll = 0;
        }
    } else {
        roll = roll + 50 - shot_accuracy;
    }
    if (roll == 0) {
        roll = 1;
    }
    spread = length * roll / 200;
    if (spread == 0) {
        spread = 1;
    }
    spread_x = spread;
    spread_y = spread;
    if (GAP(point_x, start_x) > GAP(point_y, start_y)) {
        if (spread / 2 >= GAP(point_x, start_x)) {
            spread_x = GAP(point_x, start_x) * 2 - 1;
        }
    } else {
        if (spread / 2 >= GAP(point_y, start_y)) {
            spread_y = GAP(point_y, start_y) * 2 - 1;
        }
    }
    point_x = point_x + random_upto(spread_x) - spread_x / 2;
    point_y = point_y + random_upto(spread_y) - spread_y / 2;
    spread = spread / 2;
    if (spread == 0) {
        spread = 1;
    }
    point_z += random_upto(spread / 2) - spread / 4;
}

#include "game.h"

/*
 * @00043ed0: find the region that holds the point (x, y). The x range wraps
 * around when its low end is above its high end. Returns the region's code,
 * or 0 when no region holds the point.
 */
short find_region(short x, short y)
{
    struct region_rec *region;
    short code;
    short i;
    short inside;

    code = 0;
    region = regions;
    for (i = 0; i < REGION_COUNT; i++) {
        inside = 0;
        if (region->x_lo < region->x_hi) {
            if (x >= region->x_lo && x <= region->x_hi) {
                inside = 1;
            }
        } else {
            if (x >= region->x_lo || x <= region->x_hi) {
                inside = 1;
            }
        }
        if (inside && y >= region->y_lo && y <= region->y_hi) {
            code = region->code;
            break;
        }
        region++;
    }
    return code;
}

#include "game.h"

/*
 * @000436a0: converts the point (x, y) with pick_globe_point. Nothing is
 * stored
 * when its longitude is -1. Otherwise globe_rotation gets the longitude as
 * seen from the other side of the turn (0 stays 0), and globe_tilt the
 * latitude: its size when south of the equator, the other side otherwise.
 */
void store_pick_offsets(short x, short y)
{
    struct point16 pos;

    pos = pick_globe_point(x, y);
    if (pos.x == -1) {
        return;
    }
    if (pos.x == 0) {
        globe_rotation = 0;
    } else {
        globe_rotation = LON_UNITS - pos.x;
    }
    if (pos.y < 0) {
        globe_tilt = -pos.y;
    } else {
        globe_tilt = LON_UNITS - pos.y;
    }
}

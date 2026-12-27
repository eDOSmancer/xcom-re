#include "game.h"

/*
 * @0003a710: classifies the offset dx = x2 - x1, dy = y2 - y1 into one of
 * eight sectors, 0 to 7. The sector borders are the lines dx = 0, dy = 0,
 * dx = dy, dx = -dy and the lines of slope 2 and 1/2 (dx = 2dy, dy = 2dx
 * and their mirror images). Sector 7 is the rest.
 */
unsigned char offset_direction(short x1, short y1, short x2, short y2)
{
    short dx = x2 - x1;
    short dy = y2 - y1;

    if (dx - 2 * dy < 0 && dx + 2 * dy <= 0) {
        return 0;
    }
    if (dx + 2 * dy > 0 && 2 * dx + dy <= 0) {
        return 1;
    }
    if (2 * dx + dy > 0 && 2 * dx - dy <= 0) {
        return 2;
    }
    if (2 * dx - dy > 0 && dx - 2 * dy <= 0) {
        return 3;
    }
    if (dx - 2 * dy > 0 && dx + 2 * dy >= 0) {
        return 4;
    }
    if (dx + 2 * dy < 0 && 2 * dx + dy >= 0) {
        return 5;
    }
    if (2 * dx + dy < 0 && 2 * dx - dy >= 0) {
        return 6;
    }
    return 7;
}

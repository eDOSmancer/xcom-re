#include "game.h"

/*
 * @0004a740: tells whether the offset (dx, dy) = (x1 - x2, y2 - y1) lies
 * in sector dir of eight, numbered 0 to 7. Sectors 0 to 3 and 4 to 7 test
 * the signs of dx, dy, dx + dy and dx - dy in turn. Any other dir gives 0.
 */
short in_sector(short x1, short y1, short x2, short y2, short dir)
{
    short dx, dy;
    short dx_copy; /* never read: the original has a second copy of dx */
    short inside = 0;
    dx_copy = dx = x1 - x2;
    dy = y2 - y1;

    switch (dir) {
    case 0:
        if (dx + dy >= 0 && dx - dy >= 0) {
            inside = 1;
        }
        break;
    case 1:
        if (dx >= 0 && dy >= 0) {
            inside = 1;
        }
        break;
    case 2:
        if (dx + dy >= 0 && dx - dy <= 0) {
            inside = 1;
        }
        break;
    case 3:
        if (dx <= 0 && dy >= 0) {
            inside = 1;
        }
        break;
    case 4:
        if (dx + dy <= 0 && dx - dy <= 0) {
            inside = 1;
        }
        break;
    case 5:
        if (dx <= 0 && dy <= 0) {
            inside = 1;
        }
        break;
    case 6:
        if (dx + dy <= 0 && dx - dy >= 0) {
            inside = 1;
        }
        break;
    case 7:
        if (dx >= 0 && dy <= 0) {
            inside = 1;
        }
        break;
    }
    return inside;
}

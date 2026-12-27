#include <stdlib.h>
#include "game.h"

/* Angles are in the program's units: a full turn is 2880. */
#define FULL_TURN 2880
#define HALF_TURN 1440
#define QUARTER_TURN 720
#define THREE_QUARTER_TURN 2160

/*
 * @00044db0: sector code of the offset from (x0, y0) to (x1, y1). The
 * horizontal offset is folded into one full turn (kept in x0). The vertical
 * offset, taken as a positive number, is compared with twice the distance of
 * the angle from the middle of its half turn: codes 0 and 4 for a far
 * offset, 2 and 6 for the middle band, and 1, 3, 5 and 7 for the rest. The
 * program does not name the codes. The parameters are reused as temporaries
 * (x0 as the angle, y1 for the result 1), as the original's registers show.
 */
short bearing_sector(short x0, short y0, short x1, short y1)
{
    short dy;
    short reach;

    x1 -= x0;
    x0 = x1;                     /* x0 is reused for the folded angle */
    if (x1 < 0) {
        x0 = x1 + FULL_TURN;
    }
    dy = y0 - y1;
    if (dy > 0) {
        if (x0 < HALF_TURN) {
            reach = QUARTER_TURN - abs(x0 - QUARTER_TURN);
            if (dy > 2 * reach) {
                return 0;
            }
            if (reach > 2 * dy) {
                return 2;
            }
            y1 = 1;                  /* the original returns it through y1 */
            return y1;
        }
        reach = QUARTER_TURN - abs(x0 - THREE_QUARTER_TURN);
        if (dy > 2 * reach) {
            return 0;
        }
        if (reach > 2 * dy) {
            return 6;
        }
        return 7;
    }
    if (x0 < HALF_TURN) {
        reach = QUARTER_TURN - abs(x0 - QUARTER_TURN);
        dy = -dy;
        if (dy > 2 * reach) {
            return 4;
        }
        if (reach > 2 * dy) {
            return 2;
        }
        return 3;
    }
    dy = -dy;
    reach = QUARTER_TURN - abs(x0 - THREE_QUARTER_TURN);
    if (dy > 2 * reach) {
        return 4;
    }
    if (reach > 2 * dy) {
        return 6;
    }
    return 5;
}

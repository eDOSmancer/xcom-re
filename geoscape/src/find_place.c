#include "game.h"

#define PLACE_COUNT 37

/*
 * @00043f40: find the entry of places that holds the point (x, y). The
 * x range wraps around when its low end is above its high end. Returns the
 * code of the entry, or -1 when none holds the point.
 */
short find_place(short x, short y)
{
    struct region_rec *place;
    short code;
    short i;
    short inside;

    code = -1;
    place = places;
    for (i = 0; i < PLACE_COUNT; i++) {
        inside = 0;
        if (place->x_lo < place->x_hi) {
            if (x >= place->x_lo && x <= place->x_hi) {
                inside = 1;
            }
        } else {
            if (x >= place->x_lo || x <= place->x_hi) {
                inside = 1;
            }
        }
        if (inside && y >= place->y_lo && y <= place->y_hi) {
            code = place->code;
            break;
        }
        place++;
    }
    return code;
}

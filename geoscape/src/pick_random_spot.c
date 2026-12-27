#include "game.h"

#define SPOTS 10            /* boxes for each kind of place in a region */
#define NO_SPOT -1
#define GLOBE_TURN 2880     /* a full turn: 360 degrees in 1/8 degree */
#define GLOBE_HALF_TURN 1440
#define GLOBE_POLE 720      /* 90 degrees */

/*
 * @00016e40: a random point in a region, at one of its six kinds of place.
 * Boxes are drawn until one is in use, then a point in the box. A latitude
 * beyond 90 degrees is mirrored over the pole, and the longitude wraps at
 * 360 degrees. The flag found is inferred: it leaves no instruction of its
 * own, but only with it the original's second copy of spot appears.
 */
struct point16 pick_random_spot(short region, short place)
{
    short spot;
    struct point16 p;
    short found;

    found = 0;
    while (found == 0) {
        spot = random_upto(SPOTS - 1);
        if (place_spots[region][place][spot].lon != NO_SPOT) {
            found = 1;
        }
    }
    p.x = place_spots[region][place][spot].lon;
    p.y = place_spots[region][place][spot].lat;
    p.x += random_upto(place_spots[region][place][spot].lon_range);
    p.y += random_upto(place_spots[region][place][spot].lat_range);
    if (p.y > GLOBE_POLE) {
        p.y = GLOBE_HALF_TURN - p.y;
        p.x += GLOBE_HALF_TURN;
    }
    if (p.x >= GLOBE_TURN) {
        p.x -= GLOBE_TURN;
    }
    return p;
}

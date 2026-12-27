#include "game.h"

/*
 * @00043700: sets globe_rotation from longitude of slot `index`: the value is
 * taken from a full turn (LON_UNITS) unless it is zero. Then sets
 * globe_tilt from latitude: negated when negative, otherwise taken from
 * a full turn.
 */
void set_slot_angles(short index)
{
    if (location[index].longitude != 0) {
        globe_rotation = LON_UNITS - location[index].longitude;
    } else {
        globe_rotation = 0;
    }
    if (location[index].latitude < 0) {
        globe_tilt = -location[index].latitude;
    } else {
        globe_tilt = LON_UNITS - location[index].latitude;
    }
}

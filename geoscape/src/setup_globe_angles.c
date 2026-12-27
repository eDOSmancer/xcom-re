#include "game.h"

#define HALF_TURN (LON_UNITS / 2)

/*
 * @0002d1f0: sets up the start longitude in time_longitude from game_hour
 * (120 units each), minutes (2 units each) and seconds (more than
 * 30 count as one unit), then lon_angle from it and the globe's
 * rotation, and tilt_angle from the globe's tilt. Clears globe_lat.
 */
void setup_globe_angles(void)
{
    short tilt;

    time_longitude = HALF_TURN - game_hour * 120;
    time_longitude -= minutes * 2;
    if (seconds > 30) {
        time_longitude--;
    }
    if (time_longitude < 0) {
        time_longitude += LON_UNITS;
    }
    tilt = globe_tilt;
    globe_lat = 0;
    lon_angle = time_longitude + globe_rotation;
    if (lon_angle != 0) {
        lon_angle = LON_UNITS - lon_angle;
    }
    if (tilt < 0) {
        tilt_angle = tilt;
        tilt_angle = -tilt_angle;
    } else {
        tilt_angle = LON_UNITS - tilt;
    }
}

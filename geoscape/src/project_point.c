#include "game.h"

#define QUARTER_TURN (LON_UNITS / 4)
#define TRIG_BITS 10    /* the tables hold 1024 for 1.0 */
#define NO_POINT -10000 /* x of a point on the far side */

/*
 * @0002c7d0: the point of the globe at longitude lon and latitude lat on
 * the screen, for the rotation and the tilt of the globe. The point is
 * relative to the centre of the globe; globe_radius is the radius. On the
 * far side x is NO_POINT and y is not set.
 */
struct point16 project_point(short lon, short lat)
{
    int sin_tilt;
    int sin_lat;
    int sin_lon;
    int cos_tilt;
    int cos_lon;
    int y;
    int cos_lat;
    struct point16 p;
    int x;

    lon += globe_rotation;
    if (lon > LON_UNITS) {
        lon -= LON_UNITS;
    }

    if (lat >= 0) {
        cos_lat = cos_table[lat];
        sin_lat = sine_table[lat];
    } else {
        cos_lat = sine_table[lat + QUARTER_TURN];
        sin_lat = -sine_table[-lat];
    }
    cos_tilt = cos_table[globe_tilt];
    sin_tilt = sine_table[globe_tilt];
    cos_lon = cos_table[lon];
    sin_lon = sine_table[lon];

    if (cos_lat * cos_tilt * cos_lon >= sin_tilt * sin_lat << TRIG_BITS) {
        y = (cos_tilt * sin_lat * globe_radius >> 2 * TRIG_BITS)
          + ((cos_lon * sin_tilt >> TRIG_BITS) * cos_lat * globe_radius
             >> 2 * TRIG_BITS);
        p.y = y;
        x = cos_lat * sin_lon * globe_radius >> 2 * TRIG_BITS;
        p.x = x;
    } else {
        p.x = NO_POINT;
    }
    return p;
}

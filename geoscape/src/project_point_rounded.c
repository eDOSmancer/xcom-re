#include "game.h"

#define QUARTER_TURN (LON_UNITS / 4)
#define TRIG_BITS 10    /* the tables hold 1024 for 1.0 */
#define NO_POINT -10000 /* x of a point on the far side */
#define HALF_BIT 2      /* the half of a product >> (2 * TRIG_BITS - 2) */

/*
 * @0002c8d0: as project_point, but with rounded coordinates: the point of
 * the globe at longitude lon and latitude lat on the screen, relative to
 * the centre of the globe. On the far side x is NO_POINT and y is not set.
 * y is the sum of two products; each is cut off, and the halves that were
 * lost are added afterwards. The sum of the halves is 0, 2 or 4, so the
 * test for 6 never holds. The separate values cos_value, value and
 * height_high are inferred from the registers.
 */
struct point16 project_point_rounded(short lon, short lat)
{
    int cos_lon;
    int depth_part;
    int product;            /* first the sum of the halves of y */
    int cos_value;
    int x;
    int half;
    int height_part;
    int sin_tilt;
    int depth_high;
    int cos_lat;
    int cos_tilt;
    int value;
    struct point16 p;
    int sin_lat;
    int y;
    int height_high;
    int sin_lon;

    lon += globe_rotation;
    if (lon > LON_UNITS) {
        lon -= LON_UNITS;
    }

    if (lat >= 0) {
        cos_value = cos_table[lat];
        cos_lat = cos_value;
        value = sine_table[lat];
        sin_lat = value;
    } else {
        cos_lat = sine_table[lat + QUARTER_TURN];
        sin_lat = -sine_table[-lat];
    }
    cos_tilt = cos_table[globe_tilt];
    sin_tilt = sine_table[globe_tilt];
    value = cos_table[lon];
    cos_lon = value;
    sin_lon = sine_table[lon];

    if (cos_lat * cos_tilt * cos_lon >= sin_tilt * sin_lat << TRIG_BITS) {
        depth_part = (cos_lon * sin_tilt >> TRIG_BITS) * cos_lat
                   * globe_radius;
        depth_high = depth_part >> 2 * TRIG_BITS;
        height_part = globe_radius * (sin_lat * cos_tilt);
        height_high = height_part >> 2 * TRIG_BITS;
        y = depth_high + height_high;
        half = height_part >> 2 * TRIG_BITS - 2 & HALF_BIT;
        product = (depth_part >> 2 * TRIG_BITS - 2 & HALF_BIT) + half;
        p.y = y;
        if (product == 3 * HALF_BIT) {
            p.y += 2;
        } else if (product >= HALF_BIT) {
            p.y++;
        }

        product = globe_radius * (cos_lat * sin_lon);
        x = product >> 2 * TRIG_BITS;
        product >>= 2 * TRIG_BITS - 1;
        p.x = x;
        if (product & 1) {
            p.x++;
        }
    } else {
        p.x = x = NO_POINT;
    }
    return p;
}

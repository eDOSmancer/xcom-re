#include "game.h"

/* A turn is LON_UNITS table entries; a quarter turn is 720 of them. */
#define QUARTER_TURN (LON_UNITS / 4)
#define HALF_TURN (LON_UNITS / 2)
#define THREE_QUARTER_TURN (LON_UNITS * 3 / 4)

/* The sine table is fixed point: TRIG_ONE stands for 1.0. */
#define TRIG_ONE 1024
#define TRIG_SQUARE (TRIG_ONE * TRIG_ONE)

/*
 * @0002d290: the point of the globe at longitude lon and latitude lat as
 * x, y, z, for the rotation and the tilt of the globe; z points to the
 * viewer and globe_radius is the radius. Only sine_table is read, the
 * cosines come from the entry a quarter turn away. x and y are rounded:
 * for x, carry is twice the value and its lowest bit is the half; for y the
 * half bits of the two terms, each 0 or 2, are added in carry.
 */
struct point3 globe_point_3d(short lon, short lat)
{
    int y;
    int carry;
    int sin_lat;
    int sin_lon;
    int half;
    int sin_tilt;
    struct point3 p;
    int cos_tilt;
    int cos_lat;
    int cos_lon;

    lon += globe_rotation;
    if (lon > LON_UNITS) {
        lon -= LON_UNITS;
    }

    if (lat >= 0) {
        cos_lat = sine_table[QUARTER_TURN - lat];
        sin_lat = sine_table[lat];
    } else {
        cos_lat = sine_table[QUARTER_TURN + lat];
        sin_lat = -sine_table[-lat];
    }

    if (globe_tilt <= QUARTER_TURN) {
        cos_tilt = sine_table[QUARTER_TURN - globe_tilt];
        sin_tilt = sine_table[globe_tilt];
    } else if (globe_tilt <= HALF_TURN) {
        cos_tilt = sine_table[globe_tilt - QUARTER_TURN];
        cos_tilt = -cos_tilt;
        sin_tilt = sine_table[HALF_TURN - globe_tilt];
    } else if (globe_tilt <= THREE_QUARTER_TURN) {
        cos_tilt = sine_table[THREE_QUARTER_TURN - globe_tilt];
        cos_tilt = -cos_tilt;
        sin_tilt = -sine_table[globe_tilt - HALF_TURN];
    } else {
        cos_tilt = sine_table[globe_tilt - THREE_QUARTER_TURN];
        sin_tilt = -sine_table[LON_UNITS - globe_tilt];
    }

    if (lon <= QUARTER_TURN) {
        cos_lon = sine_table[QUARTER_TURN - lon];
        sin_lon = sine_table[lon];
    } else if (lon <= HALF_TURN) {
        cos_lon = -sine_table[lon - QUARTER_TURN];
        sin_lon = sine_table[HALF_TURN - lon];
    } else if (lon <= THREE_QUARTER_TURN) {
        cos_lon = -sine_table[THREE_QUARTER_TURN - lon];
        sin_lon = -sine_table[lon - HALF_TURN];
    } else {
        cos_lon = sine_table[lon - THREE_QUARTER_TURN];
        sin_lon = -sine_table[LON_UNITS - lon];
    }

    p.z = cos_lat * cos_tilt / TRIG_ONE * cos_lon * globe_radius / TRIG_SQUARE
        - sin_lat * sin_tilt * globe_radius / TRIG_SQUARE;
    y = cos_lon * sin_tilt / TRIG_ONE * cos_lat * globe_radius / TRIG_SQUARE
      + cos_tilt * sin_lat * globe_radius / TRIG_SQUARE;
    p.y = y;
    p.x = cos_lat * sin_lon * globe_radius / TRIG_SQUARE;

    half = cos_lon * sin_tilt / (TRIG_ONE / 4) * cos_lat * globe_radius
         / TRIG_SQUARE;
    half &= 2;
    y = cos_tilt * sin_lat * globe_radius / (TRIG_SQUARE / 4);
    y &= 2;
    carry = half + y;
    if (carry == 6) {
        p.y += 2;
    } else if (carry >= 2) {
        p.y++;
    }

    carry = cos_lat * sin_lon * globe_radius / (TRIG_SQUARE / 2);
    if (carry & 1) {
        if (carry > 0) {
            p.x++;
        } else {
            p.x--;
        }
    }
    return p;
}

#include "game.h"

#define SINE_BITS 10
#define QUARTER 720 /* a quarter turn, in table entries */

/*
 * @00043e40: the point of a unit globe at longitude lon and latitude lat,
 * as three coordinates scaled by 1024. The table of cosines is the table of
 * sines, a quarter turn on.
 */
struct point3 rotate_xy(short lon, short lat)
{
    struct point3 point;
    int sine;
    int cosine;
    int height;
    int radius;

    if (lat >= 0) {
        radius = cos_table[lat];
        height = sine_table[lat];
    } else {
        radius = sine_table[lat + QUARTER];
        height = -sine_table[-lat];
    }
    cosine = cos_table[lon];
    sine = sine_table[lon];
    point.z = (radius * cosine) >> SINE_BITS;
    point.x = (radius * sine) >> SINE_BITS;
    point.y = height;
    return point;
}

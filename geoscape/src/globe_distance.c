#include <math.h>
#include "game.h"

/*
 * @00043dc0: the straight-line distance between two points of the globe,
 * each given by longitude and latitude, through space (the chord, not the
 * arc). Points are the rotate_xy coordinates scaled by 1024; the fraction of
 * the result is dropped.
 */
short globe_distance(short lon1, short lat1, short lon2, short lat2)
{
    struct point3 a;
    struct point3 b;
    int dist;

    a = rotate_xy(lon1, lat1);
    b = rotate_xy(lon2, lat2);
    dist = (a.x - b.x) * (a.x - b.x);
    dist += (a.y - b.y) * (a.y - b.y);
    dist += (a.z - b.z) * (a.z - b.z);
    dist = (int)sqrt(dist);
    return dist;
}

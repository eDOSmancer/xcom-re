#include <math.h>
#include <stdlib.h>
#include "game.h"

#define HALF_WIDTH 128 /* centre of the globe on the screen */
#define HALF_HEIGHT 100
#define FULL_TURN 360.0f
#define UNITS 8.0f /* angles of the globe are kept in eighths of a degree */
#define PER_DEGREE 0.00555555556f /* 1 / 180 */

/*
 * @000424b0: the point of the globe under the screen point (px, py), as
 * longitude (low word) and latitude (high word) in eighths of a degree.
 * The longitude is -1 when the point lies beside the globe. The arc sine
 * gives two longitudes; the one is taken that is not behind the globe, and
 * when both can be seen the one whose height fits the point better.
 * INFERRED: `if (ring == 0.0f)`. The original tests the value there and
 * does nothing with the result; the store in it is dead, since north is
 * set again below, and leaves no code.
 */
struct point16 pick_globe_point(short px, short py)
{
    struct point16 pos;
    float lon2_next;
    float lon2;
    float lon1;
    float lon1_next;
    float cos_tilt;
    float ring;
    float sin_tilt;
    float sin_lat;
    float turned;
    float d1;
    float north;
    float cos_lat;
    float c1;
    float d2;
    float a1;
    float w;
    float x;
    float lat;
    float y;
    float xx;
    float back;
    float lon;
    float a2;
    float side;
    float ny;
    float mid_next;
    float yy;
    float nx;
    float q;
    float mid;

    x = px - HALF_WIDTH;
    pos.x = -1;
    y = py - HALF_HEIGHT;

    if (abs((int)x) <= globe_radius && abs((int)y) <= globe_radius) {
        nx = x * (1.0f / globe_radius);
        ny = y * (1.0f / globe_radius);
        xx = nx * nx;
        yy = ny * ny;
        if (xx + yy <= 1.0f) {
            side = sqrt(1.0f - xx - yy);
            ring = sqrt(1.0f - xx);
            if (ring == 0.0f) {
                north = 0.0f;
            }
            q = side / ring;
            if (q > 1.0f) {
                q = 1.0f;
            } else if (q < -1.0f) {
                q = -1.0f;
            }
            lat = (float)acos(q) * 180.0f / pi;
            if (ny < 0.0f) {
                lat = FULL_TURN - lat;
            }
            turned = FULL_TURN - globe_tilt * 0.125f + lat;
            if (turned >= FULL_TURN) {
                turned -= FULL_TURN;
            }
            w = sin(turned * PER_DEGREE * pi) * ring;
            w = asin(w);
            north = w * 180.0f / pi;
            if (north == 90.0f || north == -90.0f) {
                back = 0.0f;
            } else {
                back = nx / cos(w);
            }
            lon1 = (float)asin(back) * 180.0f / pi;
            mid = 180.0f - lon1;
            mid_next = mid + FULL_TURN;
            if (lon1 >= 0.0f) {
                lon2 = mid;
                lon1_next = lon1 + FULL_TURN;
                lon2_next = mid_next;
            } else {
                lon1 = mid;
                lon2 = 540.0f - lon1;
                lon1_next = mid_next;
                lon2_next = lon2 + FULL_TURN;
            }
            if (lon1 * UNITS > globe_rotation) {
                if (lon2 * UNITS > globe_rotation + LON_UNITS) {
                    lon2 = -1.0f;
                }
            } else if (lon2 * UNITS > globe_rotation) {
                lon1 = lon2;
                if (lon1_next * UNITS > globe_rotation + LON_UNITS) {
                    lon2 = -1.0f;
                } else {
                    lon2 = lon1_next;
                }
            } else {
                lon1 = lon1_next;
                if (lon2_next * UNITS < globe_rotation + LON_UNITS) {
                    lon2 = lon2_next;
                } else {
                    lon2 = -1.0f;
                }
            }
            lon1 = (lon1 * UNITS - globe_rotation) * 0.125f;
            if (lon1 < 0.0f) {
                lon1 += FULL_TURN;
            }
            lon2 = (lon2 * UNITS - globe_rotation) * 0.125f;
            if (lon2 < 0.0f) {
                lon2 += FULL_TURN;
            }
            if (lon2 == -1.0f) {
                lon = lon1;
            } else {
                cos_lat = cos(north * PER_DEGREE * pi);
                sin_lat = sin(north * PER_DEGREE * pi);
                cos_tilt = cos(globe_tilt * 0.125f * PER_DEGREE * pi);
                sin_tilt = sin(globe_tilt * 0.125f * PER_DEGREE * pi);

                a1 = (lon1 * UNITS + globe_rotation) * 0.125f;
                if (a1 > FULL_TURN) {
                    a1 -= FULL_TURN;
                }
                a1 = a1 * PER_DEGREE * pi;
                c1 = cos(a1);
                if (cos_lat * cos_tilt * c1 >= sin_lat * sin_tilt) {
                    a1 = (lon2 * UNITS + globe_rotation) * 0.125f;
                    if (a1 > FULL_TURN) {
                        a1 -= FULL_TURN;
                    }
                    a1 = a1 * PER_DEGREE * pi;
                    c1 = cos(a1);
                    if (cos_lat * cos_tilt * c1 >= sin_lat * sin_tilt) {
                        d2 = ny - (c1 * sin_tilt * cos_lat
                            + sin_lat * cos_tilt);
                        a2 = (lon1 * UNITS + globe_rotation) * 0.125f;
                        if (a2 > FULL_TURN) {
                            a2 -= FULL_TURN;
                        }
                        a2 = a2 * PER_DEGREE * pi;
                        c1 = cos(a2);
                        d1 = ny - (c1 * sin_tilt * cos_lat
                            + sin_lat * cos_tilt);
                        if (d1 < 0.0f) {
                            d1 = -d1;
                        }
                        if (d2 < 0.0f) {
                            d2 = -d2;
                        }
                        if (d1 < d2) {
                            lon = lon1;
                        } else {
                            lon = lon2;
                        }
                    } else {
                        lon = lon1;
                    }
                } else {
                    lon = lon2;
                }
            }
            north *= UNITS;
            lon *= UNITS;

            pos.x = lon;
            if (lon < 0.0f) {
                lon -= pos.x;
                if (lon < -0.5f) {
                    pos.x--;
                }
            } else {
                lon -= pos.x;
                if (lon > 0.5f) {
                    pos.x++;
                }
            }
            if (pos.x >= LON_UNITS) {
                pos.x -= LON_UNITS;
            }
            pos.y = north;
            if (north < 0.0f) {
                north -= pos.y;
                if (north < -0.5f) {
                    pos.y--;
                }
            } else {
                north -= pos.y;
                if (north > 0.5f) {
                    pos.y++;
                }
            }
        }
    }
    return pos;
}

#include <stdlib.h>
#include "game.h"

#define CENTRE_X 128 /* centre of the globe on the screen */
#define CENTRE_Y 100
#define TURN 0xb40   /* longitudes: a full turn */
#define HALF_TURN 0x5a0
#define NEAR_ZOOM 180 /* below this globe_radius the globe is drawn large */
#define MID_ZOOM 450

/*
 * @0002cd00: draw one polygon of the world table (3 or 4 corners). The
 * corners are projected into poly_corners. A polygon whose corners are all
 * on the far side is skipped; when the globe is large, the corners that are
 * behind are pushed out to the edge of the globe. While drawing_world is set
 * the polygon is only handed to hit_test_polygon. Otherwise it is drawn with
 * the band of its mean position, and the zoom level changes the shade.
 * Three variables have two jobs each (inferred from the registers): x is
 * first a flag, 1 while every corner is behind; index becomes the mean
 * longitude and y the mean latitude.
 */
void draw_world_polygon(short index)
{
    short i;
    short step_y;
    struct world_rec *rec;
    short band;
    short y;
    short all_front;
    struct globe_point p;
    short x;
    short front[4];
    short step_x;
    short count;

    rec = world_recs;
    rec += index;
    all_front = 1;
    x = 1;

    p = project_globe_point(rec->lon0, rec->lat0);
    if (p.front != -1) {
        x = 0;
    } else {
        all_front = 0;
    }
    poly_corners[0].x = p.x + CENTRE_X;
    poly_corners[0].y = p.y + CENTRE_Y;
    front[0] = p.front;

    p = project_globe_point(rec->lon1, rec->lat1);
    if (p.front != -1) {
        x = 0;
    } else {
        all_front = 0;
    }
    poly_corners[1].x = p.x + CENTRE_X;
    poly_corners[1].y = p.y + CENTRE_Y;
    front[1] = p.front;

    p = project_globe_point(rec->lon2, rec->lat2);
    if (p.front != -1) {
        x = 0;
    } else {
        all_front = 0;
    }
    poly_corners[2].x = p.x + CENTRE_X;
    poly_corners[2].y = p.y + CENTRE_Y;
    front[2] = p.front;

    if (rec->lon3 == -1) {
        count = 3;
    } else {
        count = 4;
        p = project_globe_point(rec->lon3, rec->lat3);
        poly_corners[3].x = p.x + CENTRE_X;
        poly_corners[3].y = p.y + CENTRE_Y;
        front[3] = p.front;
    }
    if (p.front != -1) {
        x = 0;
    } else {
        all_front = 0;
    }

    if (all_front == 0 && x == 0 && globe_radius < NEAR_ZOOM) {
        /* corners behind the globe go to its edge */
        for (i = 0; i < count; i++) {
            if (front[i] == -1) {
                x = poly_corners[i].x;
                y = poly_corners[i].y;
                if (x < CENTRE_X) {
                    step_x = -1;
                } else {
                    step_x = 1;
                }
                if (y < CENTRE_Y) {
                    step_y = -1;
                } else {
                    step_y = 1;
                }
                x -= CENTRE_X;
                y -= CENTRE_Y;
                while (x * x + y * y < globe_radius_squared) {
                    x += step_x;
                    y += step_y;
                }
                poly_corners[i].x = x + CENTRE_X;
                poly_corners[i].y = y + CENTRE_Y;
            }
        }
        all_front = 1;
    }
    if (all_front == 0) {
        return;
    }
    if (drawing_world != 0) {
        hit_test_polygon(count, index);
        return;
    }

    index = rec->lon0;
    if (abs(index - rec->lon1) > HALF_TURN) {
        index += TURN + rec->lon1;
        index /= 2;
        if (index >= TURN) {
            index -= TURN;
        }
    } else {
        index += rec->lon1;
        index /= 2;
    }
    if (abs(index - rec->lon2) > HALF_TURN) {
        index += TURN + rec->lon2;
        index /= 2;
        if (index >= TURN) {
            index -= TURN;
        }
    } else {
        index += rec->lon2;
        index /= 2;
    }
    if (count == 4) {
        if (abs(index - rec->lon3) > HALF_TURN) {
            index += TURN + rec->lon3;
            index /= 2;
            if (index >= TURN) {
                index -= TURN;
            }
        } else {
            index += rec->lon3;
            index /= 2;
        }
    }
    y = rec->lat0;
    y += rec->lat1;
    y += rec->lat2;
    if (count == 4) {
        y += rec->lat3;
    }
    y = y / count;
    band = lon_band(index, y);
    if (globe_radius < NEAR_ZOOM) {
        fill_polygon(count, rec->shade + 26, band);
    } else if (globe_radius < MID_ZOOM) {
        fill_polygon(count, rec->shade + 13, band);
    } else {
        fill_polygon(count, rec->shade, band);
    }
}

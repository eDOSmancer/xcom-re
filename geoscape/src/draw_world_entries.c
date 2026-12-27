#include "game.h"

/* Entries of the world table used at most. */
#define WORLD_MAX 666

/*
 * @00042ce0: sets the three globe values globe_radius..4 from the rotation
 * and the tilt, takes the point (rotation, tilt) from project_point and
 * stores its low word (+0x80) and high word (+0x64) in find_x and
 * find_y. Then draw_world_polygon is called for each world record until one
 * has -1 in its first word or WORLD_MAX records have been done. The three
 * values and drawing_world are restored at the end. Meaning of the globals
 * is not known.
 */
void draw_world_entries(short rotation, short tilt)
{
    short saved_d0;
    short saved_d2;
    short i;
    struct point16 point;
    short saved_d4;

    saved_d0 = globe_radius;
    saved_d2 = globe_tilt;
    saved_d4 = globe_rotation;
    globe_radius = LON_UNITS / 4;
    if (rotation == 0) {
        globe_rotation = 0;
    } else {
        globe_rotation = LON_UNITS - rotation;
    }
    if (tilt < 0) {
        globe_tilt = -tilt;
    } else {
        globe_tilt = LON_UNITS - tilt;
    }
    hit_value = -1;
    drawing_world = 1;
    point = project_point(rotation, tilt);
    find_x = point.x + 0x80;
    find_y = point.y + 0x64;
    i = 0;
    while (world_recs[i].lon0 != -1
           && i < WORLD_MAX) {
        draw_world_polygon(i);
        i++;
    }
    globe_tilt = saved_d2;
    globe_rotation = saved_d4;
    drawing_world = 0;
    globe_radius = saved_d0;
}

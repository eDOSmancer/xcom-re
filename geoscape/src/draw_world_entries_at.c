#include "game.h"

/* Entries of the world table used at most. */
#define WORLD_MAX 666

/*
 * @00042c40: takes the point (x, y) as it is, without the offsets of
 * draw_world_entries, stores it in find_x and find_y, and calls
 * draw_world_polygon for each world record until one has -1 in its first word
 * or
 * WORLD_MAX records have been done. hit_value is -1 before the calls: the
 * callee sets it when the point is on a polygon. Meaning of the globals is
 * not known.
 */
void draw_world_entries_at(short x, short y)
{
    short i;

    i = 0;
    find_x = x;
    find_y = y;
    hit_value = -1;
    drawing_world = 1;
    while (world_recs[i].lon0 != -1
           && i < WORLD_MAX) {
        draw_world_polygon(i);
        i++;
    }
    drawing_world = 0;
}

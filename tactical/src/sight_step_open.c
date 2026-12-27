#include "game.h"

/* clear `way` when the wall record `part` (0 = no wall) stops the sight */
#define WALL_CLOSES(part, way) \
    if ((part) != 0) { \
        rec = &mcd_records[part]; \
        if (rec->stop_los) { \
            way = 0; \
        } \
    }

/* the same for the object of a cell, which has to be big as well */
#define OBJECT_CLOSES(part, way) \
    if ((part) != 0) { \
        rec = &mcd_records[part]; \
        if (rec->big_wall && rec->stop_los) { \
            way = 0; \
        } \
    }

/*
 * @00049990: can the sight pass from (x, y) to the neighbouring cell (x1, y1)
 * on level z? `open` says whether the line is still open; the return value
 * is the same after this step. Parts 1 and 2 of a cell are its two walls,
 * part 3 is the object on it. For a diagonal step the two cells beside it are
 * two ways round the corner (`route` and `other`), and one open way is enough.
 * With `mark` set the seemap byte of (x, y) gets the sides that were
 * reached (1 and 2), or all of 7 when the step is open; after that the object
 * of (x, y) itself closes the line for the steps to come.
 */
short sight_step_open(short x, short y, short z, short open,
        short x1, short y1, short mark)
{
    short route;
    short other;
    short dy;
    short dx;
    unsigned char *a;
    short idx;
    unsigned char *b;
    unsigned char *cur;
    unsigned char *to;
    struct mcd_rec *rec;

    idx = z * level_cells + y * grid_width + x;
    if (open) {
        dy = y - y1;
        dx = x - x1;
        cur = cell_address(x, y, z);
        to = cell_address(x1, y1, z);
        if (dy == -1 && dx == 0) {
            WALL_CLOSES(to[2], open)
        } else if (dy == -1 && dx == 1) {
            a = cell_address(x1 + 1, y1, z);
            route = open;
            other = open;
            WALL_CLOSES(to[2], route)
            b = cell_address(x1, y1 - 1, z);
            OBJECT_CLOSES(b[3], route)
            WALL_CLOSES(a[1], other)
            WALL_CLOSES(a[2], other)
            OBJECT_CLOSES(a[3], other)
            if (mark && route) {
                seemap[idx] |= 1;
            }
            WALL_CLOSES(cur[1], route)
            if (route || other) {
                open = 1;
            } else {
                open = 0;
            }
        } else if (dy == 0 && dx == 1) {
            if (mark) {
                seemap[idx] |= 1;
            }
            WALL_CLOSES(cur[1], open)
        } else if (dy == 1 && dx == 1) {
            a = cell_address(x1 + 1, y1, z);
            b = cell_address(x1, y1 + 1, z);
            route = open;
            other = open;
            WALL_CLOSES(a[1], route)
            OBJECT_CLOSES(a[3], route)
            if (mark && route) {
                seemap[idx] |= 2;
            }
            WALL_CLOSES(b[2], other)
            OBJECT_CLOSES(b[3], other)
            if (mark && other) {
                seemap[idx] |= 1;
            }
            WALL_CLOSES(cur[2], route)
            WALL_CLOSES(cur[1], other)
            if (route || other) {
                open = 1;
            } else {
                open = 0;
            }
        } else if (dy == 1 && dx == 0) {
            if (mark) {
                seemap[idx] |= 2;
            }
            WALL_CLOSES(cur[2], open)
        } else if (dy == 1 && dx == -1) {
            b = cell_address(x1, y1 + 1, z);
            route = open;
            other = open;
            WALL_CLOSES(to[1], route)
            a = cell_address(x1 - 1, y1, z);
            OBJECT_CLOSES(a[3], route)
            if (mark && route) {
                seemap[idx] |= 2;
            }
            WALL_CLOSES(b[2], other)
            WALL_CLOSES(b[1], other)
            OBJECT_CLOSES(b[3], other)
            WALL_CLOSES(cur[2], route)
            if (route || other) {
                open = 1;
            } else {
                open = 0;
            }
        } else if (dy == 0 && dx == -1) {
            WALL_CLOSES(to[1], open)
        } else {
            a = cell_address(x1 - 1, y1, z);
            b = cell_address(x1, y1 - 1, z);
            route = open;
            other = open;
            WALL_CLOSES(to[2], route)
            WALL_CLOSES(b[1], route)
            OBJECT_CLOSES(b[3], route)
            WALL_CLOSES(to[1], other)
            WALL_CLOSES(a[2], other)
            OBJECT_CLOSES(a[3], other)
            if (route || other) {
                open = 1;
            } else {
                open = 0;
            }
        }
        if (mark && open) {
            seemap[idx] |= 7;
            rec = &mcd_records[cur[3]];
            if (rec->stop_los) {
                open = 0;
            }
        }
    }
    return open;
}

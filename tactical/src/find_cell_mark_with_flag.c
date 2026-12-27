#include "game.h"

#define MARK_COUNT 400

/*
 * @00044e10: the mark on the cell (y, x, z) whose blast_kind equals flag, or
 * NULL when there is none. Same search as find_cell_mark, with the flag
 * taken as a parameter instead of being tested for non-zero.
 */
struct cell_mark *find_cell_mark_with_flag(unsigned char y, unsigned char x,
                                           unsigned char z, unsigned char flag)
{
    short i;
    struct cell_mark *mark;
    struct cell_mark *hit;

    hit = NULL;
    mark = cell_marks;
    for (i = 0; i < MARK_COUNT; i++) {
        if (mark->blast_kind == flag && mark->y_00 == y && mark->x_01 == x
                && mark->z_02 == z) {
            hit = mark;
            break;
        }
        mark++;
    }
    return hit;
}

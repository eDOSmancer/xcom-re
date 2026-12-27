#include "game.h"

#define MARK_COUNT 400

/*
 * @00044e80: the mark in use on the cell at (x, y, z), or NULL when the cell
 * has none.
 */
struct cell_mark *find_cell_mark(short x, short y, short z)
{
    short i;
    struct cell_mark *mark;
    short found;

    found = 0;
    mark = cell_marks;
    for (i = 0; i < MARK_COUNT; i++) {
        if (mark->blast_kind != 0 && mark->y_00 == y && mark->x_01 == x
                && mark->z_02 == z) {
            found = 1;
            break;
        }
        mark++;
    }
    if (found == 0) {
        mark = NULL;
    }
    return mark;
}

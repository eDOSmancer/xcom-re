#include "game.h"

#define MARK_COUNT 400

/*
 * @00021800: the mark in use on the cell at (x, y, z). When the cell has
 * none, the first free mark, or NULL when all are in use.
 */
struct cell_mark *find_or_free_mark(short x, short y, short z)
{
    short i;
    struct cell_mark *mark = cell_marks;
    struct cell_mark *free_mark = NULL;
    short found = 0;

    for (i = 0; i < MARK_COUNT; i++) {
        if (mark->blast_kind == 0) {
            if (free_mark == NULL) {
                free_mark = mark;
            }
        } else if (mark->y_00 == y && mark->x_01 == x
                && mark->z_02 == z) {
            found = 1;
            break;
        }
        mark++;
    }
    if (found == 0) {
        mark = free_mark;
    }
    return mark;
}

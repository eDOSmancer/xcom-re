#include "game.h"

#define MARK_COUNT 400

/*
 * @00044b50: 1 when one of the marks has blast_kind equal to 1 and sits at the
 * cell (y, x, z), else 0. Flag_07 is not tested here.
 */
unsigned char is_cell_marked(unsigned char y, unsigned char x,
                             unsigned char z)
{
    unsigned char found;
    short i;
    struct cell_mark *mark;

    found = 0;
    mark = cell_marks;
    for (i = 0; i < MARK_COUNT; i++) {
        if (mark->blast_kind == 1 && mark->y_00 == y && mark->x_01 == x
                && mark->z_02 == z) {
            found = 1;
            break;
        }
        mark++;
    }
    return found;
}

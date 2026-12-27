#include "game.h"

#define MARK_COUNT 400
#define CELL_BIT2 0x04

/*
 * @0004a470: for each of the 400 entries that have blast_kind set and flag_07
 * clear, looks up the grid cell (y, x, z) in the flag bytes at seemap
 * and sets flag_07 when bit 2 of that cell is set.
 */
void mark_cells_with_bit2(void)
{
    struct cell_mark *mark;
    short i;
    short index;

    mark = cell_marks;
    for (i = 0; i < MARK_COUNT; i++) {
        if (mark->blast_kind != 0 && mark->flag_07 == 0) {
            index = mark->z_02 * level_cells + mark->y_00 * grid_width
                + mark->x_01;
            if ((seemap[index] & CELL_BIT2) != 0) {
                mark->flag_07 = 1;
            }
        }
        mark++;
    }
}

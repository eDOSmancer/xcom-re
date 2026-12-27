#include "game.h"

#define MARK_COUNT      400     /* records in cell_marks */
#define BITS_PER_BYTE   8
#define ALL_BITS        0xff

/*
 * @00044bc0: for each mark of kind 2 or 3 on the cell (y, x, z), free the
 * mark and clear the cell's bit in the cell bitmap.
 */
void clear_cell_bit(unsigned char y, unsigned char x, unsigned char z)
{
    short i;
    struct cell_mark *mark;
    int index;
    short byte_index;
    unsigned char mask;
    short n;

    mark = cell_marks;
    for (i = 0; i < MARK_COUNT; i++, mark++) {
        if ((mark->blast_kind == 2 || mark->blast_kind == 3)
            && mark->y_00 == y && mark->x_01 == x && mark->z_02 == z) {
            mark->blast_kind = 0;
            index = mark->z_02 * level_cells + mark->y_00 * grid_height
                    + mark->x_01;
            byte_index = index / BITS_PER_BYTE;
            n = index % BITS_PER_BYTE;
            mask = 1;
            mask <<= n;
            mask = ALL_BITS - mask;
            smoke_bitmap[byte_index] &= mask;
        }
    }
}

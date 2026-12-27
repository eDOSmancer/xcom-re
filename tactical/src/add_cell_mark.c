#include "game.h"

#define BITS_PER_BYTE 8
#define MAX_COUNT 15

/*
 * @00044cf0: put a mark on the cell (y, x, z) unless one with blast_kind equal
 * to 1 is already there. When another mark with the given flag sits on the
 * cell, its count_03 grows by count (at most 15) and its step is raised.
 * Otherwise a mark is picked and filled in, and the cell's bit is set in the
 * bitmap.
 */
void add_cell_mark(signed char y, signed char x, signed char z,
                   signed char count, short flag)
{
    short shade;
    struct cell_mark *fresh;
    struct cell_mark *mark;
    int index;
    unsigned char mask;
    short byte_no;

    if (is_cell_marked(y, x, z) == 0) {
        mark = find_cell_mark_with_flag(y, x, z, flag);
        if (mark != NULL) {
            mark->count_03 += count;
            if (mark->count_03 > MAX_COUNT) {
                mark->count_03 = MAX_COUNT;
            }
            mark->step_05++;
        } else {
            fresh = pick_cell_mark();
            fresh->y_00 = y;
            fresh->x_01 = x;
            fresh->z_02 = z;
            fresh->count_03 = count;
            if (count < 0) {
                fresh->count_03 = 0;
            }
            if (fresh->count_03 > MAX_COUNT) {
                fresh->count_03 = MAX_COUNT;
            }
            fresh->step_05 = 1;
            fresh->blast_kind = flag;
            fresh->flag_07 = 0;
            shade = random_upto(3);
            fresh->frame_offset = shade;
            index = x + (z * level_cells + grid_height * y);
            byte_no = index / BITS_PER_BYTE;
            mask = 1;
            mask <<= index % BITS_PER_BYTE;
            smoke_bitmap[byte_no] |= mask;
        }
    }
}

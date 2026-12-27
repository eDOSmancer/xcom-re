#include "game.h"

#define BITS_PER_BYTE   8
#define NOT_FLAMMABLE   0xff
#define MAX_COUNT       12

/*
 * @000448d0: try to light the cell (y, x, z). The cell must lie on the
 * grid and its terrain must be able to burn (flammable is not 255). The
 * chance in per cent is 15 less a tenth of flammable, plus bonus. When it
 * wins the dice and the cell has no mark yet, a mark with blast_kind set is
 * put on it and the cell's bit is set in the bitmap.
 */
void ignite_cell(signed char y, signed char x, signed char z,
                 signed char bonus)
{
    short bit;
    short shade;
    struct cell_mark *mark;
    unsigned char mask;
    int index;
    short byte_no;
    unsigned char *cell;
    int roll;
    struct mcd_rec *terrain;
    signed char chance;

    if (y >= 0 && y < grid_height && x >= 0 && x < grid_width) {
        cell = cell_address(x, y, z);
        if (cell[3] != 0) {
            terrain = &mcd_records[cell[3]];
        } else {
            terrain = &mcd_records[cell[0]];
        }
        if (terrain->flammable != NOT_FLAMMABLE) {
            chance = 15 - terrain->flammable / 10 + bonus;
            if (chance < 0) {
                chance = 0;
            }
            roll = random_upto(100);
            if (chance > roll) {
                if (is_cell_marked(y, x, z) == 0) {
                    clear_cell_bit(y, x, z);
                    mark = pick_cell_mark();
                    if (mark != NULL) {
                        mark->y_00 = y;
                        mark->x_01 = x;
                        mark->z_02 = z;
                        mark->count_03 = 15 - terrain->flammable / 10;
                        if (mark->count_03 <= 0) {
                            mark->count_03 = 1;
                        }
                        if (mark->count_03 > MAX_COUNT) {
                            mark->count_03 = MAX_COUNT;
                        }
                        mark->fuel_left = terrain->fuel + 1;
                        mark->step_05 = 1;
                        mark->blast_kind = 1;
                        mark->flag_07 = 0;
                        shade = random_upto(3);
                        mark->frame_offset = shade;
                        index = z * level_cells + y * grid_height + x;
                        byte_no = index / BITS_PER_BYTE;
                        bit = index % BITS_PER_BYTE;
                        mask = 1;
                        mask <<= bit;
                        smoke_bitmap[byte_no] |= mask;
                    }
                }
            }
        }
    }
}

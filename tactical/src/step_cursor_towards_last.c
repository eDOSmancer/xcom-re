#include <stdlib.h>
#include "game.h"

/* Positions are in units of 16 to a cell: shifted down by 4 */
#define UNITS_PER_CELL  16

/*
 * @000413f0: move the cursor (cursor_x, cursor_y) one step
 * towards the last position, by the mode in cursor_tile_type. Mode 1 steps x,
 * mode 2 steps y, mode 3 steps the axis with the longer distance when the
 * cell at the cursor is flagged in DAT_00081285. Returns nothing.
 */
void step_cursor_towards_last(void)
{
    short c2e;
    short c30;
    short c26;
    short c28;
    unsigned char *cell;

    c30 = point_y / UNITS_PER_CELL;
    c2e = point_x / UNITS_PER_CELL;
    c28 = start_y / UNITS_PER_CELL;
    c26 = start_x / UNITS_PER_CELL;


    if (cursor_tile_type == 1 && c2e > c26) {
        cursor_x--;
    }
    if (cursor_tile_type == 2 && c28 < c30) {
        cursor_y--;
    }
    if (cursor_tile_type == 3) {
        cell = cell_address(cursor_x, cursor_y,
            cursor_z);
        if (cell[3] != 0 && DAT_00081285[cell[3]][0] != 0) {
            if (abs(c2e - c26) >= abs(c30 - c28) && c2e > c26) {
                cursor_x--;
            }
            if (abs(c30 - c28) >= abs(c2e - c26) && c28 < c30) {
                cursor_y--;
            }
        }
    }
}

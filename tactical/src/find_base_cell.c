#include "game.h"

#define AREA_SIZE 16 /* the area searched is 16 cells wide and high */
#define AREA_MARGIN 8 /* the block's position is the middle of the area */
#define RAMP_RANGE 0x14

/*
 * @0001da00: look through the 16 x 16 cells around the position given in
 * the 24-byte block of the current unit (rows and columns from 8 before it
 * to 7 after it). The first cell on the grid that walk_to_target reaches from
 * the block's cell, and whose object terrain record has xcom_base set, is
 * stored in DAT_00075730 (row), target_cell (column) and DAT_00075734
 * (level). Returns 1 when one is found, else 0.
 */
short find_base_cell(void)
{
    unsigned char *block;
    short row;
    short col;
    short level;
    short i;
    short j;
    unsigned char *cell;
    short found;

    found = 0;
    block = route_records + current_unit->route_index * 24;
    row = block[0] - AREA_MARGIN;
    level = block[2];
    for (i = 0; i < AREA_SIZE; i++, row++) {
        col = block[1] - AREA_MARGIN;
        for (j = 0; j < AREA_SIZE; j++, col++) {
            if (row >= 0 && row < grid_height && col >= 0
                    && col < grid_width) {
                setup_line(block[1], block[0], col, row);
                setup_ramp(block[1], block[0], block[2], col, row, level);
                if (walk_to_target(block[1], block[0], block[2], col, row,
                                 level, RAMP_RANGE) != 0) {
                    cell = cell_address(col, row, level);
                    if (cell[3] != 0
                            && mcd_records[cell[3]].xcom_base != 0) {
                        target_cell[1] = row;
                        target_cell[0] = col;
                        target_cell[3] = level;
                        found = 1;
                        /* GOTO: leave both loops */
                        goto done;
                    }
                }
            }
        }
    }
done:
    return found;
}

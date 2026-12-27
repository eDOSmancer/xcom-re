#include "game.h"

/*
 * @00027230: the height of the ground in the cell at (x, y, z): that of the
 * cell's object (its byte 3) if it has one, else that of its floor (byte 0).
 */
signed char cell_ground_level(short y, short x, short z)
{
    signed char result;
    unsigned char *cell;
    struct mcd_rec *record;

    cell = cell_address(x, y, z);
    record = &mcd_records[cell[0]];
    if (cell[3] != 0) {
        record = &mcd_records[cell[3]];
    }
    result = record->t_level;
    return result;
}

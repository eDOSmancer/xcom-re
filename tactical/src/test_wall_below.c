#include "game.h"

/*
 * @0003d910: returns 1 when a wall of the four cells that start at (x, y)
 * in layer z blocks the unit, otherwise 0. A wall blocks when the terrain
 * record of the wall has 0xff in tu_cost for the unit's move type (unit
 * move_mode: 0 walk, 1 slide, 2 fly). The walls checked are the north wall
 * of (x, y + 1) and the west and north walls of the cells at x + 1.
 */
short test_wall_below(short y, short x, short z, struct entry14 *self)
{
    unsigned char move_type;
    unsigned char *cell;
    struct mcd_rec *rec;
    int mode;
    short result = 0;

    move_type = self->source->move_mode;
    cell = cell_address(x, y + 1, z);
    if (cell[2] != 0) {
        rec = &mcd_records[cell[2]];
        mode = move_type;
        if (rec->tu_cost[mode] == 0xff) {
            result = 1;
        }
    }
    cell = cell_address(x + 1, y, z);
    if (cell[1] != 0) {
        rec = &mcd_records[cell[1]];
        mode = move_type;
        if (rec->tu_cost[mode] == 0xff) {
            result = 1;
        }
    }
    cell = cell_address(x + 1, y + 1, z);
    if (cell[1] != 0) {
        rec = &mcd_records[cell[1]];
        mode = move_type;
        if (rec->tu_cost[mode] == 0xff) {
            result = 1;
        }
    }
    if (cell[2] != 0) {
        rec = &mcd_records[cell[2]];
        mode = move_type;
        if (rec->tu_cost[mode] == 0xff) {
            result = 1;
        }
    }
    return result;
}

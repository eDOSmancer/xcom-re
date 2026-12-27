#include "game.h"

#define STEP_HEIGHT 16          /* in units of t_level; name inferred */

/*
 * @0003b360: level change of a step from cell (x1, y1, z1) to (x2, y2, z2).
 * 0: no change, or the target lies outside the map. -1: the start is a full
 * step down and the cell below the target has a floor. Upwards, for a unit
 * without bit_1: 1, and one more for each cell above the target whose top
 * part has no floor.
 */
short count_floorless_above(short x1, short y1, short z1, short x2, short y2,
        short z2)
{
    short result = 0;
    int tile;
    unsigned char *cell;
    struct mcd_rec *rec;

    if (y2 < 0 || y2 >= grid_height || x2 < 0 || x2 >= grid_width || z2 < 0
            || z2 >= grid_levels) {
        result = 0;
    } else {
        cell = (unsigned char *)cell_address(x1, y1, z1);
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
            if (rec->t_level <= -STEP_HEIGHT) {
                cell = (unsigned char *)cell_address(x2, y2, z2 - 1);
                if (cell[0] == 0 || cell[3] == 0) {
                    rec = &mcd_records[cell[0]];
                } else {
                    rec = &mcd_records[cell[3]];
                }
                if (rec->no_floor == 0) {
                    result = -1;
                }
            }
        }
        cell = (unsigned char *)cell_address(x2, y2, z2);
        if (cell[3] != 0) {
            rec = &mcd_records[cell[3]];
        } else {
            rec = &mcd_records[cell[0]];
        }
        if (rec->t_level >= STEP_HEIGHT || rec->no_floor != 0) {
            if (current_unit->bit_1 == 0) {
                result = 1;
                while (rec->no_floor != 0) {
                    cell = (unsigned char *)cell_address(x2, y2,
                            z2 + result);
                    tile = cell[3] != 0 ? cell[3] : cell[0];
                    rec = &mcd_records[tile];
                    if (rec->no_floor != 0) {
                        result++;
                    }
                }
            }
        }
    }
    return result;
}

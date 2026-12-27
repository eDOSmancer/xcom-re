#include "game.h"

#define LEVEL_OFFSET 24 /* the level is measured from 24 */
#define STEP_LIMIT 10 /* a step of this or more is too big */
#define STEP_FLOOR (-8) /* a step below this is too big */

/*
 * @0003c780: the ground of the cell (x, y, z), or of the one above it when
 * the cell has no floor, seen from a unit whose feet are at `level`. An
 * object counts before the floor. tile_level becomes the level of that
 * ground and step_up the step up to it. A step down of more than 8 in
 * the cell itself gives 1, everything else 0.
 */
short check_level_step(short y, short x, short z, signed char level)
{
    unsigned char *cell;
    int tile;
    struct mcd_rec *record;
    short too_big;
    short rise;

    too_big = 0;
    cell = cell_address(x, y, z);
    record = &mcd_records[cell[0]];
    if (record->no_floor != 0) {
        cell = cell_address(x, y, z + 1);
        if (cell[3] != 0) {
            tile = cell[3];
        } else {
            tile = cell[0];
        }
        record = &mcd_records[tile];
        tile_level = record->t_level;
        if ((short)level + LEVEL_OFFSET - record->t_level < STEP_LIMIT) {
            rise = tile_level - level;
            step_up = rise + LEVEL_OFFSET;
        } else {
            tile_level = 0;
            step_up = -level;
        }
    } else {
        if (cell[3] != 0) {
            record = &mcd_records[cell[3]];
        }
        tile_level = record->t_level;
        step_up = tile_level - level;
        if (step_up < STEP_FLOOR) {
            too_big = 1;
        }
    }
    return too_big;
}

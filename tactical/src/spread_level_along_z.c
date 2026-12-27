#include "game.h"

#define LEVEL_FLOOR 10       /* a level below this stops the spread */

/*
 * @000228b0: spreads the level of the cell (x, y, z) along its column: first
 * down from z, then up from z.
 */
void spread_level_along_z(short x, short y, short z)
{
    short tile;
    unsigned char below;
    unsigned char *grid;
    unsigned char above;
    struct mcd_rec *rec;
    short k;

    grid = (unsigned char *)grid_cell_address(x, y, z);
    if (*grid > LEVEL_FLOOR) {
        below = *grid;
        k = z - 1;
        while (k >= 0 && below != 0) {
            tile = *cell_address(x, y, k);
            rec = &mcd_records[tile];
            if (use_smoke != 0) {
                below -= rec->smoke_block;
            } else {
                below -= 2 * rec->he_block;
            }
            if (below < LEVEL_FLOOR) {
                break;
            }
            below -= LEVEL_FLOOR;
            if (below > *grid) {
                *grid = below;
            }
            k--;
        }
        above = *grid;
        k = z + 1;
        while (k < grid_levels && above != 0) {
            tile = *cell_address(x, y, k - 1);
            rec = &mcd_records[tile];
            if (use_smoke != 0) {
                above -= rec->smoke_block;
            } else {
                above -= 2 * rec->he_block;
            }
            if (above < LEVEL_FLOOR) {
                break;
            }
            above -= LEVEL_FLOOR;
            if (above > *grid) {
                *grid = above;
            }
            k++;
        }
    }
}

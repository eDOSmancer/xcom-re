#include "game.h"

/*
 * @0002c050: go through every cell of the grid. For its west and north wall
 * bytes (bytes 1 and 2 of the 4-byte cell): when the wall's terrain record
 * has is_open equal to 1 and find_double_mark says 0 for the cell, the wall
 * is
 * replaced by the record's alt_mcd. The call gets (y, x, y, x - 1, z).
 */
void replace_walls_by_alt_record(void)
{
    unsigned char *p;
    short z;
    short y;
    short x;
    short wall;

    p = (unsigned char *)map + 1;
    for (z = 0; z < grid_levels; z++) {
        for (y = 0; y < grid_height; y++) {
            for (x = 0; x < grid_width; x++) {
                if (*p != 0) {
                    wall = *p;
                    if (mcd_records[wall].is_open == 1
                        && find_double_mark(y, x, y, x - 1, z) == 0) {
                        *p = mcd_records[wall].alt_mcd;
                    }
                }
                p++;
                if (*p != 0) {
                    wall = *p;
                    if (mcd_records[wall].is_open == 1
                        && find_double_mark(y, x, y, x - 1, z) == 0) {
                        *p = mcd_records[wall].alt_mcd;
                    }
                }
                p += 3;
            }
        }
    }
}

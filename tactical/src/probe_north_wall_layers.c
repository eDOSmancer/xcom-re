#include "game.h"

#define CELL_SIZE       16      /* x and y positions are in 16ths of a cell */
#define LEVEL_SIZE      24      /* heights are in 24ths of a level */
#define LAYERS          12      /* loft layers of a terrain record */
#define TRIES           3

/*
 * @00045e50: probe the north wall of cell (x, y, z): put the probe point
 * at the cell and ask find_entry_at_cursor (kind 2); then, for each of
 * the 12 layers of the cell's wall that is set, ask about three points
 * of the wall's line, three times over. Returns the first non-zero
 * answer, or 0.
 */
short probe_north_wall_layers(short y, short x, short z)
{
    short result = 0;
    short k;
    short attempt;
    short layer;
    struct mcd_rec *record;

    point_y = y * CELL_SIZE;
    point_x = x * CELL_SIZE + 8;
    point_z = z * LEVEL_SIZE + 11;
    result = find_entry_at_cursor(2);
    if (result == 0) {
        record = &mcd_records[(cell_address(x, y, z))[2]];
        point_y = y * CELL_SIZE;
        for (k = 0; k < LAYERS; k++) {
            layer = probe_layers[k];
            if (record->loft[layer] != 0) {
                for (attempt = 0; attempt < TRIES; attempt++) {
                    point_x = x * CELL_SIZE + 8;
                    point_z = z * LEVEL_SIZE + 23 - 2 * layer;
                    result = find_entry_at_cursor(2);
                    if (result != 0) {
                        break;
                    }
                    point_x = x * CELL_SIZE + 1;
                    result = find_entry_at_cursor(2);
                    if (result != 0) {
                        break;
                    }
                    point_x = x * CELL_SIZE + 14;
                    result = find_entry_at_cursor(2);
                    if (result != 0) {
                        break;
                    }
                }
                if (result != 0) {
                    break;
                }
            }
            if (result != 0) {
                break;
            }
        }
    }
    return result;
}

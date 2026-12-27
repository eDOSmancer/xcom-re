#include "game.h"

#define CELL_SIZE       16      /* x and y positions are in 16ths of a cell */
#define LEVEL_SIZE      24      /* heights are in 24ths of a level */
#define LAYERS          12      /* loft layers of a terrain record */
#define OBJECT_KIND     3       /* what find_entry_at_cursor looks for */

/*
 * @00045fa0: probe the object layers of cell (x, y, z): ask
 * find_entry_at_cursor (kind 3) about the cell centre, then, for each of
 * the 12 layers of the cell's object (byte 3) that is set, about nine
 * points around the centre, with offsets of 3, 8 and 13 in each
 * direction. Returns the first non-zero answer, or 0.
 */
short probe_object_layers(short y, short x, short z)
{
    struct mcd_rec *record;
    short k;
    short layer;
    short result = 0;

    point_y = y * CELL_SIZE + 8;
    point_x = x * CELL_SIZE + 8;
    point_z = z * LEVEL_SIZE + 12;
    result = find_entry_at_cursor(OBJECT_KIND);
    if (result == 0) {
        record = &mcd_records[(cell_address(x, y, z))[3]];
        for (k = 0; k < LAYERS; k++) {
            layer = probe_layers[k];
            if (record->loft[layer] != 0) {
                point_z = z * LEVEL_SIZE + 23 - 2 * layer;
                point_y = y * CELL_SIZE + 8;
                point_x = x * CELL_SIZE + 8;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_x = x * CELL_SIZE + 3;
                point_y = y * CELL_SIZE + 3;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_y = y * CELL_SIZE + 13;
                point_x = x * CELL_SIZE + 13;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_y = y * CELL_SIZE + 3;
                point_x = x * CELL_SIZE + 13;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_y = y * CELL_SIZE + 13;
                point_x = x * CELL_SIZE + 3;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_y = y * CELL_SIZE + 8;
                point_x = x * CELL_SIZE + 3;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_x = x * CELL_SIZE + 13;
                point_y = y * CELL_SIZE + 8;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_y = y * CELL_SIZE + 3;
                point_x = x * CELL_SIZE + 8;
                result = find_entry_at_cursor(OBJECT_KIND);
                if (result != 0) {
                    break;
                }
                point_y = y * CELL_SIZE + 13;
                point_x = x * CELL_SIZE + 8;
                result = find_entry_at_cursor(OBJECT_KIND);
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

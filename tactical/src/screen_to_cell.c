#include "game.h"

#define CELL_W          16      /* screen pixels per cell step in x */
#define CELL_UNITS      32      /* units per cell in both directions */

/*
 * @00023580: the map cell (x, y) under the screen position (a, b), the
 * inverse of cell_to_screen. Each value is divided by CELL_UNITS, rounding
 * down: x from a + 2 * b - (CELL_W * grid_height - 2), y from
 * CELL_W * grid_height + 1 + 2 * b - a.
 */
struct cell_point screen_to_cell(short a, short b)
{
    struct cell_point cell;

    cell.x = 2 * b + a - (CELL_W * grid_height - 2);
    if (cell.x >= 0) {
        cell.x = cell.x / CELL_UNITS;
    } else {
        cell.x -= CELL_UNITS;
        cell.x = cell.x / CELL_UNITS;
    }
    cell.y = CELL_W * grid_height + 1 + 2 * b - a;
    if (cell.y >= 0) {
        cell.y = cell.y / CELL_UNITS;
    } else {
        cell.y -= CELL_UNITS;
        cell.y = cell.y / CELL_UNITS;
    }
    return cell;
}

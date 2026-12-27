#include "game.h"

/*
 * @0002e1e0: address of the cell (x, y, z) in the grid at grid_base.
 * Cells are one byte; x varies fastest, then y, then z. A coordinate
 * outside the grid is flagged in action_index but the address is still
 * computed.
 */
char *grid_cell_address(short x, short y, short z)
{
    char *cell;

    cell = grid_base;
    if (x < 0 || x >= grid_width || y < 0 || y >= grid_height
        || z < 0 || z >= grid_levels) {
        action_index = 1;
    }
    cell += x + y * grid_width + z * level_cells;
    return cell;
}

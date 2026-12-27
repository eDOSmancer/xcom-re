#include "game.h"

/*
 * @0004a850: address of the flag byte of the grid cell (x, y, z); a row has
 * grid_width cells and a level level_cells.
 */
unsigned char *grid_cell_flag(short x, short y, short z)
{
    unsigned char *cell = seemap;

    cell += x + y * grid_width + z * level_cells;
    return cell;
}

#include "game.h"

/*
 * @0002e290: the lower of two bytes of cell (x, y, z), one from the byte
 * plane at source_map and one from the plane at source_map_2. Both planes
 * use the indexing of cell_address. No range check.
 */
unsigned char lower_plane_byte(short x, short y, short z)
{
    short index;
    unsigned char first;

    index = y * grid_width + x + level_cells * z;
    first = source_map[index];
    if (source_map_2[index] < first) {
        first = source_map_2[index];
    }
    return first;
}

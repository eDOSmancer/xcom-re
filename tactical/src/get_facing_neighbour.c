#include "game.h"

/*
 * @00035860: work out the cell one step ahead of the current unit in the
 * direction it faces (target_cell_x, target_cell_y). facing_on_map is 1 when
 * that cell is on the map, else 0.
 */
void get_facing_neighbour(void)
{
    facing_on_map = 1;
    target_cell_y = current_entry->y + facing_dy[current_unit->facing];
    if (target_cell_y < 0 || target_cell_y > grid_height) {
        facing_on_map = 0;
    }
    target_cell_x = current_entry->x + facing_dx[current_unit->facing];
    if (target_cell_x < 0 || target_cell_x > grid_width) {
        facing_on_map = 0;
    }
}

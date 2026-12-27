#include "game.h"

/*
 * @00016590: looks through the 50 entries (y, x, z, unused byte) of
 * path_nodes_2x2 for one that is a neighbour cell of (y, x) on level z and
 * that check_step_walls accepts; the matching neighbour is copied to the first
 * slot of neighbour_cells. An entry that stands diagonally past the cell
 * also counts when the line to one of its corners is short. Returns 1 when
 * one was found.
 */
short find_neighbour_entry(short y, short x, short z)
{
    unsigned char *cell = path_nodes_2x2[0];
    short *nb;
    short i;
    short j;
    short found = 0;
    int dist;
    short sum;

    set_neighbour_cells(y, x);
    for (i = 0; i < 50; cell += 4, i++) {
        if (cell[0] != 0xff) {
            nb = neighbour_cells;
            for (j = 0; j < 8; j++, nb += 3) {
                if (cell[0] == nb[0] && cell[1] == nb[1] && cell[2] == z
                        && (nb[0] != current_y || nb[1] != current_x
                            || z != current_z)) {
                    dist = offset_direction(nb[0], nb[1], y, x);
                    if (check_step_walls(nb[0], nb[1], z, y, x, dist,
                            current_unit->move_mode) == 0) {
                        neighbour_cells[0] = nb[0];
                        neighbour_cells[1] = nb[1];
                        found = 1;
                        break;
                    }
                }
            }
            if (current_entry->in_group && cell[2] == z) {
                sum = setup_line_and_sum(y, x, cell[0] + 1, cell[1]);
                if (sum < 4) {
                    found = 1;
                }
                sum = setup_line_and_sum(y, x, cell[0], cell[1] + 1);
                if (sum < 4) {
                    found = 1;
                }
                sum = setup_line_and_sum(y, x, cell[0] + 1, cell[1] + 1);
                if (sum < 4) {
                    found = 1;
                }
                if (found) {
                    dist = offset_direction(nb[0], nb[1], y, x);
                    if (check_step_walls(nb[0], nb[1], z, y, x, dist,
                            current_unit->move_mode) == 0) {
                        neighbour_cells[0] = cell[0];
                        neighbour_cells[1] = cell[1];
                    } else {
                        found = 0;
                    }
                }
            }
            if (found) {
                break;
            }
        }
    }
    return found;
}

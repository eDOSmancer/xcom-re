#include "game.h"

#define DIRECTIONS 8
#define CELL_FIELDS 3    /* y, x and direction, from set_neighbour_cells */
#define ENTRY_COUNT 80
#define SIGHT_BUDGET 20    /* walk_to_target fails when smoke costs more */

/*
 * @000425b0: look around the origin cell (current_y, current_x) for a
 * neighbour cell from which the current unit reaches a target. The step to
 * the neighbour must be free (test_entry_cell gives 0), and one of the
 * entries on the other side, whose turns_counted is not above the unit's
 * memory_turns, must be reachable from there and get a place on the screen.
 * The neighbour goes to neighbour_x (x) and neighbour_y (y), the cost to
 * neighbour_cost, which stays 0 when there is none.
 */
void test_neighbour_cells(void)
{
    short x;
    short i;
    short y;
    struct entry14 *entry;
    short dir;
    short n;

    set_neighbour_cells(current_y, current_x);
    neighbour_cost = 0;
    for (i = 0; i < DIRECTIONS; i++) {
        y = neighbour_cells[i * CELL_FIELDS];
        x = neighbour_cells[i * CELL_FIELDS + 1];
        dir = neighbour_cells[i * CELL_FIELDS + 2];
        step_cost = 0;    /* test_entry_cell adds the cost of the step */
        if (test_entry_cell(current_y, current_x, current_z, dir, y, x,
                current_z, current_entry) == 0) {
            entry = entries;
            for (n = 0; n < ENTRY_COUNT; n++) {
                /* a large unit counts once, by the first of its entries */
                if (entry->is_active && (!entry->in_group || entry->part == 0)
                        && entry->side != active_side
                        && current_unit->memory_turns >= entry->turns_counted) {
                    setup_line(x, y, entry->x, entry->y);
                    setup_ramp(x, y, current_z, entry->x, entry->y,
                            entry->level);
                    if (walk_to_target(x, y, current_z, entry->x, entry->y,
                                entry->level, SIGHT_BUDGET) != 0
                            && place_entry_on_screen(entry, y, x,
                                current_z) != 0) {
                        neighbour_y = y;
                        neighbour_x = x;
                        neighbour_cost = step_cost;
                        break;
                    }
                }
                entry++;
            }
            if (neighbour_cost != 0) {
                break;
            }
        }
    }
}

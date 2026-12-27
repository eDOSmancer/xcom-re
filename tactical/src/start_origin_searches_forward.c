#include "game.h"

/*
 * @0002ab30: the same as start_origin_searches (0002aab0), but the first
 * search gets step 1 instead of -1: when screen_mode is 1 and reselecting is
 * 0, run the two searches from the origin in the direction of the active
 * unit, then mark the slots and cells they found.
 */
void start_origin_searches_forward(void)
{
    if (screen_mode == 1 && reselecting == 0) {
        walk_step_lines(current_x, current_y, current_z,
                     current_unit->facing, 20, 1);
        collect_sector_entries(current_x, current_y, current_z,
                     current_unit->facing, 20);
        mark_slots_on_flagged_cells();
        mark_cells_with_bit2();
    }
}

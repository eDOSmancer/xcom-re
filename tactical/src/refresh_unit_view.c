#include "game.h"

/* Range of the two sweeps, in cells. */
#define VIEW_RANGE 20

/*
 * @00048fe0: refresh what the battle unit sees. The first sweep runs only in
 * mode 2 or when active_side is 0; the second always runs. Both start at the
 * origin (current_x, current_y, height current_z) and turn with the
 * facing of the unit. Then the flagged slots and cells are marked.
 */
void refresh_unit_view(void)
{
    if (DAT_00073a48 == 2 || active_side == 0) {
        look_up_and_down(current_x, current_y, current_z,
                     current_unit->facing, VIEW_RANGE);
    }
    collect_sector_entries(current_x, current_y, current_z,
                 current_unit->facing, VIEW_RANGE);
    mark_slots_on_flagged_cells();
    mark_cells_with_bit2();
}

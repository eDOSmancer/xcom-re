#include "game.h"

/*
 * @00038f40: while the wait flag mouse_button is set and mode mouse_on_map
 * is 1, look up the entry at the origin plus the offsets mouse_cell_dy and
 * mouse_cell_dx. If it is found (1), make it the current entry, clear its
 * bit 7, and refresh the view. Finally reserve_mode is set to 0.
 */
void find_origin_entry_and_refresh(void)
{
    short found;

    if (mouse_button == 1 && mouse_on_map == 1) {
        found = find_entry_at(view_y + mouse_cell_dy,
                              view_x + mouse_cell_dx,
                              view_z);
        if (found == 1) {
            screen_mode = found;
            if (screen_mode == found) {
                clear_entry_bit7();
                set_current_entry(found_index);
                refresh_unit_view();
                wait_and_set_counters();
            }
        }
    }
    reserve_mode = 0;
}

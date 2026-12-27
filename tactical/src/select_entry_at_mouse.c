#include "game.h"

#define MOUSE_LEFT 16
#define MOUSE_RIGHT 304
#define MOUSE_TOP 8
#define MOUSE_BOTTOM 144

/*
 * @00038fc0: one step of the entry-selection mode. With no is_active on the
 * current entry the mode ends. With the mouse inside the view (and
 * mouse_on_map equal to 1): a pending right_clicks_taken turns the current
 * entry toward the cell under the marker; a pending left_clicks_taken selects
 * the entry found at that cell when it is another one, else calls
 * walk_unit_path_at_once for the cell.
 */
void select_entry_at_mouse(void)
{
    short dir;
    short found;

    if (current_entry->is_active == 0) {
        screen_mode = 0;
        return;
    }
    if (mouse_on_map == 1 && mouse_x >= MOUSE_LEFT
            && mouse_x < MOUSE_RIGHT && mouse_y >= MOUSE_TOP
            && mouse_y < MOUSE_BOTTOM) {
        if (right_clicks_taken != 0) {
            dir = offset_direction(current_entry->y,
                               current_entry->x,
                               view_y + mouse_cell_dy,
                               view_x + mouse_cell_dx);
            DAT_000723de = 2;
            turn_unit_toward(current_entry, dir);
            DAT_000723de = 0;
        }
        if (left_clicks_taken != 0) {
            found = find_entry_at(view_y + mouse_cell_dy,
                                  view_x + mouse_cell_dx,
                                  view_z);
            if (found == 1 && current_index != found_index) {
                screen_mode = found;
                /* the original tests the value it has just stored */
                if (screen_mode == found) {
                    clear_entry_bit7();
                    set_current_entry(found_index);
                    refresh_unit_view();
                    wait_and_set_counters();
                    origin_search_done = 0;
                    origin_search_fwd_done = 0;
                }
            } else {
                walk_unit_path_at_once(view_y + mouse_cell_dy,
                             view_x + mouse_cell_dx, view_z);
            }
        }
    }
    if (current_entry->is_active) {
        draw_unit_bars();
    } else {
        screen_mode = 0;
    }
}

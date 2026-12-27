#include "game.h"

/*
 * @00038c00: one step of the marker. When a counter is pending
 * (left_clicks_taken) and the entry found at the marker's cell is a different
 * one that is not flagged bit_6, spend half of the unit's max_time_units from
 * its time_units: play a sound, load the mode 3 files, redraw and wait for the
 * interrupt flag. When time_units is too small, step_result is set to 1
 * instead. Either way the marker state is then reset. Without the counter,
 * a pending right_clicks_taken resets it too; any other state calls
 * draw_unit_bars.
 */
void step_marker(void)
{
    cursor_kind = 1;
    if (left_clicks_taken != 0
            && find_entry_at(view_y + mouse_cell_dy,
                             view_x + mouse_cell_dx,
                             view_z) != 0
            && found_entry->side != active_side
            && !found_entry->bit_6) {
        if (current_unit->time_units >= current_unit->max_time_units / 2) {
            play_sound(28, 63, 160);
            load_mode_files(3);
            current_unit->time_units -= current_unit->max_time_units / 2;
            draw_stat_page(found_entry);
            copy_to_screen(1);
            wait_and_set_counters();
            while (mouse_button == 0)
                ; /* VOID */
        } else {
            step_result = 1;
        }
        screen_mode = 1;
        cursor_kind = 0;
    }
    if (right_clicks_taken != 0) {
        screen_mode = 1;
        cursor_kind = 0;
        return;
    }
    if (screen_mode != 1) {
        draw_unit_bars();
    }
}

#include "game.h"

/*
 * @000384e0: redraw the view for one unit: the unit panel (when the
 * mode allows it), the key slots, a random place near the origin for
 * the marker, the origin itself and the picture; then copy the screen
 * and wait for the busy flag to clear.
 */
void redraw_unit_view(short unit)
{
    long wait_count;

    if (DAT_00073a46 == 0 || current_entry->taken_over) {
        draw_unit_panel(unit);
    }
    mark_key_slots();
    if (DAT_00073a46 != 0) {
        walk_unit_path(current_y + random_upto(15),
                     current_x + random_upto(15), current_z);
    } else {
        walk_unit_path_at_once(current_y + random_upto(15),
                     current_x + random_upto(15), current_z);
    }
    current_unit->time_units = 0;
    current_unit->morale_state = 0;
    step_result = 0;
    set_origin(current_y, current_x, current_z);
    draw_view_window();
    unpack_picture(icons_picture, screen);
    if (DAT_00073a46 == 0) {
        draw_small_number(layer_view_mode, 15, screen + 0xbc68);
        darken_mode_block();
        draw_unit_bars();
    }
    if (DAT_00073a46 == 0 || current_entry->taken_over) {
        copy_to_screen(1);
    }
    if (DAT_00073a46 == 0 || current_entry->taken_over) {
        wait_count = 650000;
        while (mouse_button == 0 && wait_count != 0) {
            wait_count--;
        }
        wait_and_set_counters();
    }
}

#include "game.h"

#define WAIT_LIMIT 650000

/*
 * @00038470: redraw the panel of unit arg when no mode is set or the
 * current entry is marked, clear two flags of the current unit, then wait
 * for mouse_button (at most WAIT_LIMIT loops) and set the counters.
 */
void refresh_unit_panel(short unit)
{
    long wait;

    if (DAT_00073a46 == 0 || (current_entry->taken_over != 0)) {
        draw_unit_panel(unit);
    }
    current_unit->time_units = 0;
    current_unit->morale_state = 0;
    if (DAT_00073a46 == 0 || (current_entry->taken_over != 0)) {
        wait = WAIT_LIMIT;
        while (mouse_button == 0 && wait != 0) {
            wait--;
        }
        wait_and_set_counters();
    }
}

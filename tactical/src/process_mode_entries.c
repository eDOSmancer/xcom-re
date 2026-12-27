#include "game.h"

/*
 * @00038270: for each entry of entries with the current mode that is
 * not a secondary entry of a group, roll its unit, then act on the unit's
 * state (morale_state: 1 refresh the panel, 2 and 3 their own routines) and
 * add 15 to morale. Afterwards mode 1 with DAT_00073a48 set marks the
 * marker with 0x11; otherwise the marker is cleared and pick_nearest_unit
 * runs.
 */
void process_mode_entries(void)
{
    struct entry14 *entry;
    struct battle_unit *unit;
    short i;

    entry = entries;
    for (i = 0; i < 80; i++, entry++) {
        if (entry->is_active != 0 && entry->side == active_side &&
            (entry->in_group == 0 || entry->part == 0)) {
            unit = entry->source;
            roll_unit_state(entry);
            if (unit->morale_state != 0) {
                set_current_entry(i);
                if (unit->morale_state == 1) {
                    refresh_unit_panel(i);
                }
                if (unit->morale_state == 2) {
                    redraw_unit_view(i);
                }
                if (unit->morale_state == 3) {
                    shoot_with_unit(i);
                }
                unit->morale += 15;
            }
        }
    }
    mouse_check_due = 0;
    if (active_side == 1 && DAT_00073a48 == 1) {
        screen_mode = 0x11;
    } else {
        screen_mode = 0;
        current_index = -1;
        pick_nearest_unit();
    }
}

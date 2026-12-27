#include "game.h"

/*
 * @00029310: while the marker is drawn (screen_mode is 1, 3, 5 or 7) and
 * reselecting is clear, step time_units of the current unit down by 4 and
 * set its is_kneeling, or, when is_kneeling is set, by 8 and clear it. This
 * happens only when time_units is large enough and does not fall inside the
 * window [limit, limit + step) of the current display mode; otherwise the
 * result code step_result is set to 12 + display mode. Then the unit view is
 * redrawn, and the marker state is cleared unless the unit has health
 * set and its entry has is_active.
 */
void step_unit_field_0c(void)
{
    short enabled = 1; /* the original tests this constant */
    short limit;

    if ((screen_mode == enabled || screen_mode == 3 || screen_mode == 5
            || screen_mode == 7) && reselecting == 0) {
        if (reserve_mode == 0) {
            limit = 0;
        } else if (reserve_mode == 1) {
            limit = snap_reserve;
        } else if (reserve_mode == 2) {
            limit = auto_reserve;
        } else {
            limit = aimed_reserve;
        }
        if (current_unit->is_kneeling == 0) {
            if (current_unit->time_units >= 4) {
                if ((limit + 4 <= current_unit->time_units
                        || current_unit->time_units < limit) && enabled != 0) {
                    current_unit->is_kneeling = 1;
                    current_unit->time_units -= 4;
                } else {
                    step_result = 12 + reserve_mode;
                }
            }
        } else {
            if (current_unit->time_units >= 8) {
                if ((limit + 8 <= current_unit->time_units
                        || current_unit->time_units < limit) && enabled != 0) {
                    current_unit->is_kneeling = 0;
                    current_unit->time_units -= 8;
                } else {
                    step_result = 12 + reserve_mode;
                }
            }
        }
        refresh_unit_view();
        reselect_current_entry();
        if (current_unit->health == 0 || current_entry->is_active == 0) {
            screen_mode = 0;
            cursor_kind = 0;
            right_clicks_taken = 0;
            left_clicks_taken = 0;
        }
    }
}

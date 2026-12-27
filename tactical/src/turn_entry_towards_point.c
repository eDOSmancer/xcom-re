#include "game.h"

/*
 * @00023250: find the facing from the origin current_y, current_x to
 * the point view_y + mouse_cell_dy, view_x + mouse_cell_dx, then
 * turn the entry current_entry to it: turn_unit_to when the active unit's
 * has_turret is set, turn_unit_toward otherwise. Returns 1 when
 * step_result is 0.
 */
short turn_entry_towards_point(void)
{
    unsigned char facing;
    short result = 0;

    facing = offset_direction(current_y, current_x,
                          view_y + mouse_cell_dy,
                          view_x + mouse_cell_dx);
    if (current_unit->has_turret != 0) {
        turn_unit_to(current_entry, facing);
        if (step_result == 0) {
            result = 1;
        }
    } else {
        turn_unit_toward(current_entry, facing);
        if (step_result == 0) {
            result = 1;
        }
    }
    return result;
}

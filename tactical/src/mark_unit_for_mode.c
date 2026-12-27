#include "game.h"

/*
 * @00029760: when screen_mode holds an odd value from 1 to 7 and
 * reselecting is zero, mark the current unit with is_marked; then call
 * pick_nearest_unit, also when screen_mode is zero.
 */
void mark_unit_for_mode(void)
{
    if ((screen_mode == 1 || screen_mode == 3 || screen_mode == 5
         || screen_mode == 7) && reselecting == 0) {
        current_unit->is_marked = 1;
        pick_nearest_unit();
    } else if (screen_mode == 0) {
        pick_nearest_unit();
    }
}

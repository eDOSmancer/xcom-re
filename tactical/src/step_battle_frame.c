#include "game.h"

/*
 * @00015fb0: one step of the battle frame. The first step sets visible_count
 * from find_nearest_visible_entry when DAT_00075720 is zero. Each flag set in
 * the has_current_slot ... DAT_00075724 group runs its routine. When the step
 * is active (visible_count and DAT_00075722 both set) the routine attack_place
 * runs and its result is returned; 6 in walk_result then marks the unit.
 */
short step_battle_frame(void)
{
    short result;

    result = 0;
    if (DAT_00075720 == 0) {
        visible_count = find_nearest_visible_entry();
    }
    if (has_field33_slot != 0) {
        try_linked_slot_action();
    }
    if (has_current_slot != 0) {
        try_key_slot_action();
    }
    if (DAT_00075738 != 0) {
        take_over_best_entry();
    }
    if (DAT_00075724 != 0) {
        unit_fires_at_spot();
    }
    if (visible_count != 0 && DAT_00075722 != 0) {
        if (DAT_00075726 == 0) {
            find_nearest_free_cell();
        }
        result = attack_place(nearest_y, nearest_x, nearest_level, 0);
        if (walk_result == 6) {
            current_unit->move_done = 1;
        }
    }
    return result;
}

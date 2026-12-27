#include "game.h"

/*
 * @00035bb0: charges the action action_index to the current unit (its
 * time_units) if the unit has enough. An entry of kind 2 is marked and
 * recorded in the first free slot of pending_hit_slots; other entries get the
 * value of pick_grid_cell added to turn_count. Sets step_result to 1 when
 * the unit cannot pay and to 8 when an entry was marked.
 */
void charge_action_to_target(void)
{
    short i;
    short result = 0;

    if (action_costs[action_index * 5] > current_unit->time_units) {
        step_result = 1;
        return;
    }
    if (item_kinds[current_key_slot->kind].trigger_mode == 2) {
        current_key_slot->rounds_or_fuse = 1;
        step_result = 8;
        for (i = 0; i < 20; i++) {
            if (pending_hit_slots[i].in_use == 0) {
                pending_hit_slots[i].in_use = 1;
                pending_hit_slots[i].target = current_key_slot;
                break;
            }
        }
    } else {
        result = pick_grid_cell(0);
        if (result != -1) {
            current_key_slot->rounds_or_fuse = turn_count + result;
        }
    }
    if (result != -1) {
        current_unit->time_units -= action_costs[action_index * 5];
    }
}

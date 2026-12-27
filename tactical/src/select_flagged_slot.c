#include "game.h"

/*
 * @00019140: for a unit below level 9, collects the flagged slots and runs
 * walk_unit_path on the position of the first one that worth_a_walk accepts.
 * Unless walk_result is set or place_slot_on_cell refuses, takes the slot
 * rate_key_slots names, marks it if its hand is set and, if it is not
 * linked, runs give_key_slot on it.
 */
void select_flagged_slot(void)
{
    short slot;
    struct key_slot *rec;

    if (current_unit->unit_kind < 9) {
        collect_flagged_slots();
        slot = find_best_slot();
        if (slot != -1 && worth_a_walk(slot) != 0) {
            rec = &key_slots[slot];
            walk_unit_path(rec->cell[0], rec->cell[1],
                         rec->cell[2]);
            if (walk_result == 0 && place_slot_on_cell(slot) == 0) {
                slot = rate_key_slots();
                rec = &key_slots[slot];
                if (rec->hand != 0) {
                    mark_slot_for_current_entry(slot);
                }
                if (slot_is_linked(slot) == 0) {
                    give_key_slot(slot);
                }
            }
        }
    }
}

#include "game.h"

/*
 * @0002bd40: for each of the 50 slots that hold kind 2 and transfer_state 0,
 * count down the timer (damage) of its unit while the unit is in
 * state 2. When the timer runs out the unit goes to state 3, and the two
 * counters units_timing and units_timed_out move one step in opposite
 * directions. Their meaning is not known.
 */
void count_down_slot_units(void)
{
    short i;
    struct slot_entry *slot;
    struct unit_rec *unit;

    for (i = 0, slot = location; i < 50; i++, slot++) {
        if (slot->kind == 2 && slot->transfer_state == 0) {
            unit = &craftlist[slot->unit];
            if (unit->work_state == 2) {
                unit->damage--;
                if (unit->damage == 0) {
                    units_timing--;
                    units_timed_out++;
                    unit->work_state = 3; /* state 3: timer done */
                }
            }
        }
    }
}

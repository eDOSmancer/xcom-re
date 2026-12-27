#include "game.h"

/*
 * @0003c180: take a slot's unit out of the detached state. Clears the bit
 * that detach_slot sets in the slot and in the unit, marks the unit inactive,
 * and counts it in units_timing or units_timed_out depending on the unit's
 * word at +0x0a. slots_flying and slots_at_work go down by one each.
 */
void clear_slot_detached(short slot)
{
    struct unit_rec *u;

    u = &craftlist[location[slot].unit];
    slots_at_work--;
    slots_flying--;
    location[slot].is_detached = 0;
    u->speed = 0;
    u->altitude = 0;
    u->is_at_base = 1;
    u->active = 0;
    u->is_detached = 0;
    if (u->damage != 0) {
        u->work_state = 2;
        units_timing++;
    } else {
        u->work_state = 3;
        units_timed_out = units_timed_out + 1;
    }
}

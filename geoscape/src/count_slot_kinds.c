#include "game.h"

#define SLOT_COUNT 50
#define SLOT_UNIT_1 1
#define SLOT_BASE_UNIT 2
#define SLOT_SITE 4
#define SLOT_UNIT_6 6
#define LAST_MISSION_PART 6
#define UNIT_KIND_11 11

/*
 * @000163b0: count the slots by their kind and the state of their units,
 * and correct the running totals that differ. Called before a game is saved.
 */
void count_slot_kinds(void)
{
    short i;
    struct unit_rec *unit;
    short timed_out;
    short hidden_sites;
    short timing;
    short at_work;
    short on_mission;
    short flying;

    at_work = 0;
    timed_out = 0;
    timing = 0;
    flying = 0;
    on_mission = 0;
    hidden_sites = 0;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (location[i].kind == SLOT_BASE_UNIT) {
            unit = &craftlist[location[i].unit];
            if (unit->work_state == 1
                && unit->is_at_base == 0) {
                at_work++;
                flying++;
            }
            if (unit->work_state == 2) {
                timing++;
            }
            if (unit->work_state == 3) {
                timed_out++;
            }
        }
        if (location[i].kind == SLOT_UNIT_1
            || location[i].kind == SLOT_UNIT_6) {
            unit = &craftlist[location[i].unit];
            flying++;
            if (unit->mission_part == LAST_MISSION_PART
                && unit->kind != UNIT_KIND_11) {
                on_mission++;
            }
        }
        if (location[i].kind == SLOT_SITE && location[i].is_hidden != 0) {
            hidden_sites++;
        }
    }
    if (slots_at_work != at_work) {
        slots_at_work = at_work;
    }
    if (units_timed_out != timed_out) {
        units_timed_out = timed_out;
    }
    if (units_timing != timing) {
        units_timing = timing;
    }
    if (slots_flying != flying) {
        slots_flying = flying;
    }
    if (slots_on_mission != on_mission) {
        slots_on_mission = on_mission;
    }
    if (hidden_site_count != hidden_sites) {
        hidden_site_count = hidden_sites;
    }
}

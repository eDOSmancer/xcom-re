#include "game.h"

/*
 * @00017df0: one step of a unit's mission. Adds a random amount to the
 * progress of the unit's mission part; then, with a chance that falls as
 * difficulty grows, picks a region (from the target's slot, or the unit's
 * own mission) and claims the free part of that mission for the unit.
 */
void advance_mission(struct unit_rec *unit, struct unit_rec *target)
{
    struct mission_part *part;
    struct mission_rec *mission;
    short part_no;
    short region;

    part_no = unit->mission_part;
    region = unit->region;
    part = &((struct mission_rec *)alien_missions)[region].part[part_no];
    /* part_no is free now and holds the new progress */
    part_no = random_upto(400) + 48 + part->progress;
    part->progress = part_no;
    if (random_upto(100) > 96 - 4 * difficulty) {
        if (random_upto(100) > 50 - 6 * difficulty) {
            region = find_region(location[target->base_slot].longitude,
                                 location[target->base_slot].latitude);
        } else {
            region = unit->region;
        }
        mission = (struct mission_rec *)alien_missions + region;
        if (mission->part[6].claim_state == -1) {
            mission->part[6].claim_state = 0;
            mission->part[6].units_spawned = 0;
            mission->part[6].progress = part6_delay;
            mission->part[6].claimed_by = unit->group;
        }
    }
}

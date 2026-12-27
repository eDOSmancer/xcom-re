#include "game.h"

#define REGIONS 12          /* rows of missions.dat */
#define MISSIONS 7          /* kinds of mission in each region */
#define WAVES 8             /* waves of one kind of mission */
#define NO_MISSION -1

/* About `delay`: half of it, and a random amount up to all of it. */
static short vary_delay(unsigned short delay)
{
    short varied;

    varied = random_upto(delay);
    varied += delay / 2;
    return varied;
}


/*
 * @00016c90: count down the running missions of all regions. When the time
 * of a mission is up, attach_unit_to_slot sends one unit of its wave and the
 * time starts again. After the last unit of the wave (field_02 of its row) the
 * next wave begins; the mission ends when it has none.
 */
void advance_mission_parts(void)
{
    struct mission_rec *mission;
    struct mission_part *part;
    short region;
    short kind;
    short wave;
    short units;

    mission = alien_missions;
    for (region = 0; region < REGIONS; region++, mission++) {
        part = mission->part;
        for (kind = 0; kind < MISSIONS; kind++, part++) {
            if (part->claim_state != NO_MISSION) {
                part->progress--;
                if (part->progress == 0) {
                    wave = part->claim_state;
                    part->progress =
                        vary_delay(mission_waves[kind][wave].delay);
                    attach_unit_to_slot(region, kind, wave, 0);
                    units = mission_waves[kind][wave].unit_count;
                    if (units == ++part->units_spawned) {
                        part->claim_state++;
                        part->units_spawned = 0;
                        wave = part->claim_state;
                        if (mission_waves[kind][wave].unit_count == -1
                                || wave == WAVES) {
                            part->claim_state = NO_MISSION;
                            part->progress = 0;
                            finish_mission_part(region, kind);
                        }
                    }
                }
            }
        }
    }
}

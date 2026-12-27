#include "game.h"

#define REGIONS 12          /* rows of zonal_data and missions.dat */
#define MISSIONS 5          /* kinds of mission that are rolled for */

/* About `delay`: half of it, and a random amount up to all of it. */
static short vary_delay(unsigned short delay)
{
    short varied;

    varied = random_upto(delay);
    varied += delay / 2;
    return varied;
}


/*
 * @00016a80: start a mission at random. A region is picked by its weight in
 * zonal_data, then a kind of mission by its weight in acts_data, which is
 * taken out; the region is cleared with its last weight. The mission gets
 * its next wave, a random delay, and who flies it, which depends on
 * months_elapsed. Does nothing if no weight is left.
 */
void start_random_mission(void)
{
    short total;
    short sum;
    short region;
    short kind;
    short pick;
    short i;
    short wave;
    short period;
    short code;

    total = 0;
    for (i = 0; i < REGIONS; i++) {
        total += zonal_data[i];
    }
    if (total == 0) {
        return;
    }
    pick = random_upto(total - 1) + 1;
    for (region = 0; region < REGIONS; region++) {
        pick -= zonal_data[region];
        if (pick <= 0) {
            break;
        }
    }

    sum = 0;
    for (kind = 0; kind < MISSIONS; kind++) {
        sum += acts_data[region][kind];
    }
    pick = random_upto(sum - 1) + 1;
    for (kind = 0; kind < MISSIONS; kind++) {
        pick -= acts_data[region][kind];
        if (pick <= 0) {
            break;
        }
    }
    /* pick is free now and holds the weight */
    pick = acts_data[region][kind];
    if (pick == sum) {
        zonal_data[region] = 0;
    }
    acts_data[region][kind] = 0;

    if (alien_missions[region].part[kind].claim_state != -1) {
        wave = alien_missions[region].part[kind].claim_state;
    } else {
        wave = 0;
        alien_missions[region].part[kind].claim_state = wave;
    }
    /* wave is free now and holds the delay */
    wave = vary_delay(mission_waves[kind][wave].delay);
    alien_missions[region].part[kind].progress = wave;

    period = 0;
    if (months_elapsed >= 1) {
        period = 1;
    }
    if (months_elapsed >= 3) {
        period = 2;
    }
    if (months_elapsed >= 6) {
        period = 3;
    }
    if (months_elapsed >= 9) {
        period = 4;
    }
    code = mission_claimer[period][kind][random_upto(9)];
    alien_missions[region].part[kind].claimed_by = code;
}

#include "game.h"

#define PART_FREE -1
#define PART_COUNTRY 3      /* works on the countries of the region */
#define PART_SITE 4         /* only puts a slot on the globe */
#define PART_POINTS 150     /* added to both totals of the month */
#define REGION_ROW 16       /* after the 16 countries, the regions */

/* About `delay`: half of it, and a random amount up to all of it. */
static short vary_delay(unsigned short delay)
{
    short varied;

    varied = random_upto(delay);
    varied += delay / 2;
    return varied;
}


/*
 * @00017380: a part of a mission is done. Part PART_COUNTRY marks one country
 * of the region in diplom_table (the first one whose in_project is not 0) and
 * adds to the month's totals of region and country. The part starts again
 * after a random delay as long as a country was left to test, and is free
 * with the last one of the region. Both parts put a slot on the globe.
 */
void finish_mission_part(short region, short part_no)
{
    short unit;
    short delay;

    unit = alien_missions[region].part[part_no].claimed_by;
    if (part_no == PART_COUNTRY) {
        if (region == 0) {
            if (diplom_table[0].in_project != 0) {
                diplom_table[0].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = 0;
                alien_stats[game_month][REGION_ROW + 0] += PART_POINTS;
                alien_stats[game_month][0] += PART_POINTS;
            } else {
                diplom_table[15].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = PART_FREE;
                alien_stats[game_month][REGION_ROW + 0] += PART_POINTS;
                alien_stats[game_month][15] += PART_POINTS;
            }
        } else if (region == 3) {
            diplom_table[10].is_leaving = 1;
            alien_missions[region].part[part_no].claim_state = PART_FREE;
            alien_stats[game_month][REGION_ROW + 3] += PART_POINTS;
            alien_stats[game_month][10] += PART_POINTS;
        } else if (region == 4) {
            if (diplom_table[2].in_project != 0) {
                diplom_table[2].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = 0;
                alien_stats[game_month][REGION_ROW + 4] += PART_POINTS;
                alien_stats[game_month][2] += PART_POINTS;
            } else if (diplom_table[3].in_project != 0) {
                diplom_table[3].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = 0;
                alien_stats[game_month][REGION_ROW + 4] += PART_POINTS;
                alien_stats[game_month][3] += PART_POINTS;
            } else if (diplom_table[4].in_project != 0) {
                diplom_table[4].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = 0;
                alien_stats[game_month][REGION_ROW + 4] += PART_POINTS;
                alien_stats[game_month][4] += PART_POINTS;
            } else if (diplom_table[5].in_project != 0) {
                diplom_table[5].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = 0;
                alien_stats[game_month][REGION_ROW + 4] += PART_POINTS;
                alien_stats[game_month][5] += PART_POINTS;
            } else {
                diplom_table[6].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = PART_FREE;
                alien_stats[game_month][REGION_ROW + 4] += PART_POINTS;
                alien_stats[game_month][6] += PART_POINTS;
            }
        } else if (region == 5) {
            if (diplom_table[12].in_project != 0) {
                diplom_table[12].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = 0;
                alien_stats[game_month][REGION_ROW + 5] += PART_POINTS;
                alien_stats[game_month][12] += PART_POINTS;
            } else {
                diplom_table[14].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = PART_FREE;
                alien_stats[game_month][REGION_ROW + 5] += PART_POINTS;
                alien_stats[game_month][14] += PART_POINTS;
            }
        } else if (region == 6) {
            diplom_table[13].is_leaving = 1;
            alien_missions[region].part[part_no].claim_state = PART_FREE;
            alien_stats[game_month][REGION_ROW + 6] += PART_POINTS;
            alien_stats[game_month][13] += PART_POINTS;
        } else if (region == 7) {
            diplom_table[9].is_leaving = 1;
            alien_missions[region].part[part_no].claim_state = PART_FREE;
            alien_stats[game_month][REGION_ROW + 7] += PART_POINTS;
            alien_stats[game_month][9] += PART_POINTS;
        } else if (region == 8) {
            if (diplom_table[7].in_project != 0) {
                diplom_table[7].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = 0;
                alien_stats[game_month][REGION_ROW + 8] += PART_POINTS;
                alien_stats[game_month][7] += PART_POINTS;
            } else {
                diplom_table[8].is_leaving = 1;
                alien_missions[region].part[part_no].claim_state = PART_FREE;
                alien_stats[game_month][REGION_ROW + 8] += PART_POINTS;
                alien_stats[game_month][8] += PART_POINTS;
            }
        } else if (region == 9) {
            diplom_table[1].is_leaving = 1;
            alien_missions[region].part[part_no].claim_state = PART_FREE;
            alien_stats[game_month][REGION_ROW + 9] += PART_POINTS;
            alien_stats[game_month][1] += PART_POINTS;
        } else if (region == 10) {
            diplom_table[11].is_leaving = 1;
            alien_missions[region].part[part_no].claim_state = PART_FREE;
            alien_stats[game_month][REGION_ROW + 10] += PART_POINTS;
            alien_stats[game_month][11] += PART_POINTS;
        } else {
            alien_missions[region].part[part_no].claim_state = PART_FREE;
        }
        if (alien_missions[region].part[part_no].claim_state == 0) {
            delay = vary_delay(mission_waves[part_no][0].delay);
            alien_missions[region].part[part_no].progress = delay;
        }
        attach_slot(region, unit);
    }
    if (part_no == PART_SITE) {
        attach_slot(region, unit);
    }
}

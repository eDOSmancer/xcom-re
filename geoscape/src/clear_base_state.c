#include "game.h"

#define SLOT_COUNT 50        /* entries of location and craftlist */
#define SOLDIER_COUNT 250
#define FACILITY_CODE 0x0e

/*
 * @00034870: take away what a base can no longer hold after it lost
 * facilities; id and base are both the number of the base. While hangars
 * are missing, craft go one at a time, in three passes: first those whose
 * slot has transfer_state set, then those that are at the base (their soldiers
 * lose their craft), then any other (its soldiers are lost). Research and
 * production stop when their rooms are too small, and soldiers leave the
 * psi lab when no facility of FACILITY_CODE is left.
 */
void clear_base_state(short id, short base)
{
    short has_lab;
    short found;
    short i;
    short unit;
    short margin;
    short j = 0;
    short pass;

    margin = count_free_hangars(id);
    if (margin < 0) {
        pass = 0;
        while (margin < 0 && pass < 3) {
            found = 0;
            for (i = 0; i < SLOT_COUNT; i++) {
                if (location[i].kind == 2) {
                    unit = location[i].unit;
                    if (craftlist[unit].base_slot == id) {
                        if (location[i].transfer_state != 0) {
                            location[i].kind = 0;
                            found = 1;
                            craftlist[unit].kind = -1;
                            margin++;
                            break;
                        }
                        if (pass == 1 && craftlist[unit].is_at_base != 0) {
                            location[i].kind = 0;
                            craftlist[unit].kind = -1;
                            margin++;
                            found = 1;
                            for (j = 0; j < SOLDIER_COUNT; j++) {
                                if (soldierlist[j].rank != -1
                                    && soldierlist[j].craft == i) {
                                    soldierlist[j].craft = -1;
                                }
                            }
                            break;
                        }
                        if (pass == 2) {
                            location[i].kind = 0;
                            craftlist[unit].kind = -1;
                            found = 1;
                            margin++;
                            for (j = 0; j < SOLDIER_COUNT; j++) {
                                if (soldierlist[j].rank != -1
                                    && soldierlist[j].craft == i) {
                                    soldierlist[j].rank = -1;
                                }
                            }
                            break;
                        }
                    }
                }
            }
            if (found == 0) {
                pass++;
            }
        }
    }
    if (base_margin(base) < 0) {
        for (i = 0; i < 96; i++) {
            baseprojects[base].scientists[i] = 0;
        }
    }
    if (base_points(base) < 0) {
        for (i = 0; i < 35; i++) {
            baseproduct[base].engineers[i] = 0;
        }
    }
    has_lab = 0;
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 6; i++) {
            if (baselist[base].module[j][i] == FACILITY_CODE) {
                has_lab = 1;
            }
        }
    }
    if (has_lab == 0) {
        for (j = 0; j < SOLDIER_COUNT; j++) {
            if (soldierlist[j].rank != -1 && soldierlist[j].base == id) {
                soldierlist[j].in_psi_lab = 0;
            }
        }
    }
}

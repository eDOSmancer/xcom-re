#include "game.h"

#define SOLDIER_COUNT 250
#define COUNT_FIELDS 5

/*
 * @0003f8f0: for the craft slot given, count the soldier on it (records of
 * soldier.dat that are in use and whose craft is the slot), then add up the
 * five counts at +0x2c of the unit record of the slot's unit. Results:
 * soldier_count (soldier), hwp_total (the sum), slot_soldiers (soldier
 * plus 4 times the sum).
 */
void count_slot_soldiers(short slot)
{
    short next_total;
    struct soldier_rec *soldier;
    struct unit_rec *unit;
    short i;
    short k;
    short matches;
    short total;

    soldier = soldierlist;
    matches = 0;
    total = 0;
    unit = &craftlist[location[slot].unit];
    hwp_total = 0;
    for (i = 0; i < SOLDIER_COUNT; i++) {
        if (soldier->rank != -1 && soldier->craft == slot) {
            next_total = total + 1;
            matches++;
            total = next_total;
        }
        soldier++;
    }
    for (k = 0; k < COUNT_FIELDS; k++) {
        hwp_total += unit->carried_items[k];
        total += unit->carried_items[k] * 4;
    }
    soldier_count = matches;
    slot_soldiers = total;
}

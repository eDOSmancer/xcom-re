#include "game.h"

/* Soldier records in the table at soldierlist. */
#define SOLDIER_COUNT 250
/* Rank of an empty record, and craft of a soldier who is not on one. */
#define EMPTY_RANK (-1)
#define NO_CRAFT (-1)

/*
 * @00044f70: 1 when a soldier of base `base` that is not recovering is
 * either on no craft, or on a craft whose unit has is_at_base set;
 * 0 otherwise. Records with rank EMPTY_RANK are empty.
 */
short base_has_available_soldier(short base)
{
    struct soldier_rec *soldier;
    int found;
    int craft;
    short unit;
    short i;

    found = 0;
    soldier = soldierlist;
    for (i = 0; i < SOLDIER_COUNT; i++, soldier++) {
        if (soldier->rank != EMPTY_RANK
            && soldier->base == base
            && soldier->recovery_days == 0) {
            craft = soldier->craft;
            if (craft == NO_CRAFT) {
                found = 1;
                break;
            }
            unit = location[craft].unit;
            if (craftlist[unit].is_at_base != 0) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

#include "game.h"

#define SLOT_COUNT 50     /* slots of location */
#define KIND_SOURCE 1     /* kind of the slots gone through */
#define KIND_BASE 3       /* kind of the slots that are bases */
#define STATE_READY 6     /* value of mission_part the unit must have */
#define STEP_BLOCKED 5    /* entry of the step table that rules it out */
#define NEAR_LIMIT 80     /* a base nearer than this can be found */
#define GRID_SIDE 6       /* squares on a side of a base */
#define SQUARE_EMPTY 0xff /* compared as int: a signed char never equals it */
#define SQUARE_SPECIAL 13 /* each one of these divides the chance further */
#define CHANCE_LEAST 15   /* percent, before the squares are counted */

/*
 * @00043ad0: for each slot of KIND_SOURCE whose unit is in STATE_READY, look
 * for a base close to it. The chance grows with the number of finished
 * squares of the base and falls with its SQUARE_SPECIAL ones. The first base
 * where the roll succeeds is written to xbase_marks.
 */
void mark_units_near_bases(void)
{
    struct slot_entry *slot;
    struct slot_entry *other;
    struct unit_rec *unit;
    struct base_rec *base;
    short y;
    short i;
    int id;
    short x;
    short special;
    short col;
    short cells;
    short chance;
    short row;
    short j;
    short distance;

    slot = location;
    for (i = 0; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != KIND_SOURCE) {
            continue;
        }
        x = slot->longitude;
        y = slot->latitude;
        id = slot->unit;
        unit = &craftlist[id];
        if (unit->mission_part != STATE_READY || unit->cell_col <= 1
            || unit_routes[unit->cell_row].arg[unit->cell_col]
               == STEP_BLOCKED) {
            continue;
        }
        other = location;
        for (j = 0; j < SLOT_COUNT; j++, other++) {
            if (other->kind != KIND_BASE) {
                continue;
            }
            distance = globe_distance(x, y, other->longitude, other->latitude);
            if (distance >= NEAR_LIMIT) {
                continue;
            }
            base = &baselist[other->unit];
            cells = 0;
            special = 0;
            for (row = 0; row < GRID_SIDE; row++) {
                for (col = 0; col < GRID_SIDE; col++) {
                    if (base->module[row][col] != SQUARE_EMPTY
                        && base->days_left[row][col] == 0) {
                        cells++;
                        if (base->module[row][col] == SQUARE_SPECIAL) {
                            special++;
                        }
                    }
                }
            }
            chance = cells / GRID_SIDE + CHANCE_LEAST;
            if (special != 0) {
                chance = chance / (special + 1);
            }
            if (random_upto(100) < chance) {
                xbase_marks[unit->region].found = 1;
                xbase_marks[unit->region].slot = j;
                break;
            }
        }
    }
}

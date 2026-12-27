#include <stddef.h>
#include "game.h"

#define NO_WAY 0xff      /* a cost of 0xff: the cell cannot be entered */
#define TU_COST offsetof(struct mcd_rec, tu_cost)

/*
 * @0003c6d0: add what the floor and the object of map cell x, y, z cost to
 * enter to step_cost. way chooses the cost: 0 to walk, 1 to slide, 2 to
 * fly. Returns 1 if one of them blocks the cell, 0 otherwise. The original
 * moves the record's address by way and then reads the first cost there.
 */
int add_cell_costs(short x, short y, short z, unsigned char way)
{
    unsigned char *cell;
    int blocked = 0;
    unsigned char *record;

    cell = cell_address(x, y, z);
    record = (unsigned char *)&mcd_records[cell[0]] + way;
    if (record[TU_COST] == NO_WAY) {
        blocked = 1;
    } else {
        step_cost += record[TU_COST];
    }
    if (cell[3] != 0) {
        record = (unsigned char *)&mcd_records[cell[3]];
        record += way;
        if (record[TU_COST] == NO_WAY) {
            blocked = 1;
        } else {
            step_cost += record[TU_COST];
        }
    }
    return blocked;
}

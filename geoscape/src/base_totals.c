#include "game.h"

#define GRID_SIDE 6
#define QUARTERS 1          /* module kind that gives room for people */
#define QUARTERS_ROOM 50
#define SOLDIER_SLOTS 250
#define TRANSFER_SLOTS 100
#define KIND_SOLDIER 2      /* transfer kinds from here on are people */
#define KIND_SCIENTIST 3
#define KIND_ENGINEER 4

/*
 * @00020d60: free room for people in the base at location loc: 50 for each
 * finished module of kind 1, minus scientists, engineers and soldiers,
 * those on their way included. The parts are left in quarters_room (room),
 * people_total (people), scientists_total, engineers_total and soldiers_total
 * (the three groups) and soldiers_no_craft (soldiers without a craft).
 */
short base_totals(short loc)
{
    struct soldier_rec *soldier;
    struct base_rec *base;
    struct slot_entry *slot;
    struct transfer_rec *tr;
    short quantity;
    short col;
    short i;
    short row;

    quarters_room = 0;
    soldiers_total = 0;
    slot = &location[loc];
    base = &baselist[slot->unit];
    tr = transfer;
    soldiers_no_craft = 0;
    soldier = soldierlist;
    for (row = 0; row < GRID_SIDE; row++) {
        for (col = 0; col < GRID_SIDE; col++) {
            if (base->module[row][col] == QUARTERS
                && base->days_left[row][col] == 0) {
                quarters_room += QUARTERS_ROOM;
            }
        }
    }

    people_total = base->scientists;
    scientists_total = people_total;
    engineers_total = base->engineers;
    people_total += engineers_total;
    for (i = 0; i < SOLDIER_SLOTS; i++) {
        if (soldier->rank != -1 && soldier->base == loc) {
            soldiers_total++;
            people_total++;
            if (soldier->craft == -1) {
                soldiers_no_craft++;
            }
        }
        soldier++;
    }

    for (i = 0; i < TRANSFER_SLOTS; i++) {
        if (tr->quantity != 0 && tr->kind >= KIND_SOLDIER
            && tr->to_base == loc) {
            people_total += tr->quantity;
            if (tr->kind == KIND_SOLDIER) {
                soldiers_total++;
            }
            if (tr->kind == KIND_SCIENTIST) {
                scientists_total += tr->quantity;
            }
            if (tr->kind == KIND_ENGINEER) {
                engineers_total += tr->quantity;
            }
        }
        tr++;
    }
    return quarters_room - people_total;
}

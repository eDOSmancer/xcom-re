#include "game.h"

#define SLOT_COUNT 50
#define SLOT_KIND_BASE 3
#define SOLDIER_COUNT 250
#define ITEM_COUNT 91
#define NO_RANK -1
#define IN_TRANSFER -2      /* `craft` of a soldier that is to be moved */
#define GRAPHIC_VEHICLE 6

/* Units of load. */
#define LOAD_SOLDIER 5
#define LOAD_CRAFT 25
#define LOAD_ITEM 5
#define LOAD_VEHICLE 20

/*
 * @00020a40: cost of a transfer from the base `base` to the slot `slot`: the
 * distance between the two, times 5, times the load, in hundredths. The load
 * counts the soldiers with craft -2, the slots with transfer_state set, and the
 * amounts in quantity of the 91 table entries. Entries of kind 0 count by
 * their graphic. (That these are the things to be moved is inferred.)
 */
int transfer_cost(short base, short slot)
{
    int cost;
    int load;
    struct slot_entry *entry;
    short index;
    short i;

    for (i = 0, entry = location; i < SLOT_COUNT; i++, entry++) {
        if (entry->kind == SLOT_KIND_BASE && entry->unit == base) {
            break;
        }
    }
    cost = globe_distance(entry->longitude, entry->latitude,
        location[slot].longitude, location[slot].latitude);
    cost *= 5;

    load = 0;
    for (i = 0; i < SOLDIER_COUNT; i++) {
        if (soldierlist[i].rank != NO_RANK
            && soldierlist[i].craft == IN_TRANSFER) {
            load += LOAD_SOLDIER;
        }
    }
    for (i = 0; i < SLOT_COUNT; i++) {
        entry = &location[i];
        if (entry->kind != 0 && entry->transfer_state != 0) {
            load += LOAD_CRAFT;
        }
    }
    for (i = 0; i < ITEM_COUNT; i++) {
        if (purchase_table[i].quantity != 0) {
            if (purchase_table[i].kind != 0) {
                load += LOAD_ITEM * purchase_table[i].quantity;
            } else {
                index = purchase_table[i].index;
                if (graphic_kind[index] == GRAPHIC_VEHICLE) {
                    load += LOAD_VEHICLE * purchase_table[i].quantity;
                } else {
                    load += purchase_table[i].quantity;
                }
            }
        }
    }
    return cost * load / 100;
}

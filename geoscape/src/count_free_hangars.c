#include "game.h"

#define GRID_SIDE 6       /* squares on a side of a base */
#define SQUARE_COUNTED 16 /* kind of square that is counted */
#define SLOT_COUNT 50     /* slots of location */
#define KIND_CRAFT 2      /* slot of a craft */
#define TRANSFER_COUNT 100
#define TRANSFER_CRAFT 1  /* kind of transfer that is counted */
#define PRODUCTION_COUNT 35
#define GRAPHIC_FIRST 200 /* items from this graphic on are counted */

/*
 * @00020bc0: room left at the base of slot `id` of location. hangars_built
 * gets the number of finished squares of kind SQUARE_COUNTED, hangars_taken
 * the number taken: craft of the base, craft on their way to it and craft
 * still to be made. Returns the difference.
 */
short count_free_hangars(short id)
{
    struct slot_entry *row;
    struct base_rec *base;
    struct production_rec *stats;
    struct transfer_rec *slot;
    short slots;
    short to_build;
    short j;
    short craft;
    short i;

    base = &baselist[location[id].unit];
    row = location;
    stats = &baseproduct[location[id].unit];
    craft = 0;
    slots = 0;
    to_build = 0;
    hangars_built = 0;
    slot = transfer;
    for (i = 0; i < GRID_SIDE; i++) {
        for (j = 0; j < GRID_SIDE; j++) {
            if (base->module[i][j] == SQUARE_COUNTED
                && base->days_left[i][j] == 0) {
                hangars_built++;
            }
        }
    }
    for (i = 0; i < SLOT_COUNT; i++, row++) {
        if (row->kind == KIND_CRAFT
            && craftlist[row->unit].base_slot == id) {
            craft++;
        }
    }
    for (i = 0; i < TRANSFER_COUNT; i++, slot++) {
        if (slot->quantity != 0 && slot->kind == TRANSFER_CRAFT
            && slot->to_base == id) {
            slots++;
        }
    }
    for (i = 0; i < PRODUCTION_COUNT; i++) {
        if (stats->hours_left[i] != 0
            && product_table[i].graphic_id >= GRAPHIC_FIRST) {
            to_build += stats->ordered[i] - stats->made[i];
        }
    }
    hangars_taken = craft + slots + to_build;
    return hangars_built - hangars_taken;
}

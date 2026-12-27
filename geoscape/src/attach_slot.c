#include "game.h"

/* Slot table: 50 entries of 20 bytes; a free entry has 0 in its first byte. */
#define SLOT_COUNT 50
/* Value of the first byte of an entry that is in use (meaning unknown). */
#define SLOT_IN_USE 4
/* Amount passed to add_to_second_totals (meaning unknown). */
#define SLOT_AMOUNT 50

/*
 * @000179a0: take the first free slot of the slot table for a unit at x.
 * The position comes from pick_random_spot; the entry gets the next serial
 * number from next_serial and add_to_second_totals is called with the new
 * position and 50. Does nothing when all slots are in use. The meaning of
 * the value 4 written to the entry is not known.
 */
void attach_slot(short x, short unit)
{
    short slot;
    struct point16 pos;
    struct slot_entry *e;
    short serial;
    short i;

    slot = -1;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (location[i].kind == 0) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        return;
    }
    location[slot].kind = SLOT_IN_USE;
    location[slot].is_hidden = 1;
    location[slot].is_detached = 0;
    location[slot].unit = (unsigned char)unit;
    pos = pick_random_spot(x, 4);
    e = &location[slot];
    e->longitude = pos.x;
    e->latitude = pos.y;
    serial = next_serial;
    next_serial = serial + 1;
    e->value = serial;
    hidden_site_count++;
    add_to_second_totals(pos.x, pos.y, SLOT_AMOUNT);
}

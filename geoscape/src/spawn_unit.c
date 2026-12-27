#include "game.h"

#define SLOT_KIND_UNIT 2
#define STATE_READY 3
#define FIELD_2C_USED 55    /* the last byte of carried_items is left alone */

/*
 * @0002af50: give a new unit of the given kind a free unit record and a free
 * slot entry. The slot takes its position fields from source_slot. Returns
 * the slot index found by find_free_slot (-1 when there is none); nothing is
 * written when either search fails. The cast and the two copies of the index
 * (result, entry) are inferred from the registers.
 */
short spawn_unit(short kind, short source_slot)
{
    int result;
    struct slot_entry *slot;
    struct unit_rec *u;
    short i;
    short unit;
    short entry;

    result = (unsigned short)find_free_slot();
    entry = result;
    unit = find_free_unit();

    if (entry != -1 && unit != -1) {
        slot = &location[entry];
        u = &craftlist[unit];

        slot->kind = SLOT_KIND_UNIT;
        slot->longitude = location[source_slot].longitude;
        slot->latitude = location[source_slot].latitude;
        slot->unit = unit;
        slot->is_hidden = 0;
        slot->is_detached = 0;
        slot->bit_2 = 0;
        slot->travel_time = 0;
        slot->move_remainder = 0;
        slot->value = next_unit_id[kind];
        slot->transfer_state = 0;
        next_unit_id[kind]++;
        slot->transfer_state = 0;

        u->weapon_1 = -1;
        u->rounds_1 = 0;
        u->weapon_2 = -1;
        u->rounds_2 = 0;
        u->field_08 = -1;
        u->damage = 0;
        u->altitude = 0;
        u->speed = 0;
        u->link = -1;
        u->fuel = 0;
        u->active = 0;
        u->work_state = STATE_READY;
        u->kind = kind;
        u->bit_4 = 0;
        u->is_at_base = 1;
        u->is_waiting_stock = 0;
        u->bit_3 = 0;
        u->bit_6 = 0;
        u->base_slot = source_slot;
        units_timed_out++;
        u->is_detached = 0;
        for (i = 0; i < FIELD_2C_USED; i++) {
            u->carried_items[i] = 0;
        }
    }
    return entry;
}

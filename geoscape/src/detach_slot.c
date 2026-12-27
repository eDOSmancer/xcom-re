#include "game.h"

/*
 * @0003c0f0: detach a slot from the link of its unit. The unit takes the
 * table word of its kind, and its second word takes the value of its last
 * word. If the unit was linked, that link is marked and cleared.
 */
void detach_slot(short slot)
{
    struct slot_entry *entry;
    struct unit_rec *unit;

    entry = location + slot;
    unit = craftlist + entry->unit;
    unit->speed = unit_kind_table[unit->kind].max_speed;
    entry->is_detached = 1;
    unit->active = 1;
    unit->slot = unit->base_slot;
    if (unit->link != -1) {
        interdata[unit->link].flag = 1;
        unit->link = -1;
    }
}

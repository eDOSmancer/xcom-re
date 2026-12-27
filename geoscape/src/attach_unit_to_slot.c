#include "game.h"

#define SLOT_COUNT 50       /* entries of location */
#define UNIT_COUNT 50       /* entries of craftlist */
#define MISSION_KIND 6      /* the kind that starts a mission */
#define TRANSFER_KIND 7     /* the kind that copies slot other_slot */
#define UNIT_KIND_MISSION 11
#define PERCENT 100

/*
 * @00016dc0: index of the first free slot in location, a slot being free
 * when its first byte is 0. Looks at the first 50. Returns -1 if all are in
 * use.
 */
short find_free_slot(void)
{
    short slot;
    short i;

    slot = -1;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (location[i].kind == 0) {
            slot = i;
            break;
        }
    }
    return slot;
}


/*
 * @00016e00: find the first unit slot that is free (kind -1) among the
 * first 50 of the unit records. Returns its index, or -1 when all are used.
 */
unsigned short find_free_unit(void)
{
    short i;
    short found = -1;

    i = 0;
    do {
        if (craftlist[i].kind == -1) {
            found = i;
            break;
        }
        i++;
    } while (i < UNIT_COUNT);
    return found;
}


/*
 * @00016730: takes the first free slot of location and the first free
 * unit of craftlist, links them and fills both for wave `wave` of a mission
 * of kind `kind` in `region`. Does nothing when either table is full.
 */
void attach_unit_to_slot(short region, short kind, short wave,
        short other_slot)
{
    short path;
    short n;
    struct slot_entry *slot;
    int rate;
    struct unit_rec *unit;
    short place;
    short u;
    short k;
    struct point16 pos;
    struct mission_rec *mission;

    n = find_free_slot();
    if (n == -1) {
        return;
    }
    u = find_free_unit();
    if (u == -1) {
        return;
    }
    unit = &craftlist[u];
    hidden_flying++;
    slots_flying++;
    if (kind == MISSION_KIND && xbase_marks[region].found == 0) {
        slots_on_mission++;
    }
    slot = &location[n];
    slot->kind = 1;
    slot->travel_time = 1;
    slot->move_remainder = 0;
    slot->value = 0;
    slot->is_hidden = 1;
    slot->is_detached = 1;
    slot->transfer_state = 0;
    slot->unit = u;
    slot->bit_2 = 0;

    if (kind == MISSION_KIND && xbase_marks[region].found != 0) {
        k = UNIT_KIND_MISSION;
    } else {
        k = mission_waves[kind][wave].unit_kind;
    }
    unit->kind = k;
    unit->damage = 0;
    path = mission_waves[kind][wave].path;
    unit->altitude = unit_routes[path].altitude[0];
    rate = unit_kind_table[unit->kind].max_speed;
    unit->speed = (unsigned int)(rate * unit_routes[path].percent[0])
            / PERCENT;
    unit->active = 2;
    unit->slot = -1;

    place = unit_routes[path].arg[0];
    pos = pick_random_spot(region, place);
    location[n].longitude = pos.x;
    location[n].latitude = pos.y;

    place = unit_routes[path].arg[1];
    pos = pick_random_spot(region, place);
    if (kind == MISSION_KIND && xbase_marks[region].found != 0) {
        unit->active = 1;
        unit->slot = xbase_marks[region].slot;
        alien_missions[region].part[kind].claim_state = -1;
    } else {
        unit->longitude = pos.x;
        unit->latitude = pos.y;
    }
    unit->is_at_base = 0;
    unit->is_detached = 0;
    unit->fuel = 0;
    unit->base_slot = 0;
    unit->mission_part = kind;
    unit->region = region;
    unit->cell_row = path;
    unit->cell_col = 0;
    mission = &alien_missions[region];
    unit->group = mission->part[kind].claimed_by;
    if (kind == TRANSFER_KIND) {
        unit->longitude = location[other_slot].longitude;
        unit->latitude = location[other_slot].latitude;
        unit->group = location[other_slot].unit;
    }
}

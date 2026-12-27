#include "game.h"

/*
 * @00016f20: advances the animation of one slot's unit. Each step counts the
 * unit's counter up; when it reaches the limit of its row in unit_routes the
 * slot is freed. Otherwise the position and the timing are updated from the
 * row, and the slot's time is set from the result.
 */
void advance_unit(short slot)
{
    struct unit_rec *unit;
    struct point16 pos;
    short row;
    short counter;
    short u;
    short dest;
    int rate;

    u = location[slot].unit;
    unit = &craftlist[u];
    counter = unit->cell_col;
    row = unit->cell_row;
    if (++counter == unit_routes[row].limit) {
        if (location[slot].is_hidden == 0) {
            confirm_slot_release(slot);
        } else {
            hidden_flying--;
        }
        slots_flying--;
        if (unit->mission_part == 6) {
            slots_on_mission--;
        }
        location[slot].kind = 0;
        unit->kind = -1;
        return;
    }
    unit->cell_col = counter;
    dest = unit_routes[row].arg[counter];
    pos = pick_random_spot(unit->region, dest);
    unit->longitude = pos.x;
    unit->latitude = pos.y;
    unit->altitude = unit_routes[row].altitude[counter];
    rate = unit_kind_table[unit->kind].max_speed;
    unit->speed = (unsigned int)(rate * unit_routes[row].percent[counter])
                  / 100;
    if (unit->altitude == 0) {
        if (unit->mission_part == 5 && unit->kind == 10) {
            show_terror_alert(slot);
            location[slot].kind = 8;
            location[slot].travel_time = 4 + random_upto(6);
            slots_flying--;
            if (location[slot].is_hidden != 0) {
                hidden_flying--;
            }
            location[slot].is_detached = 0;
            location[slot].is_hidden = 0;
            return;
        }
        location[slot].travel_time = unit_routes[row].last;
        return;
    }
    location[slot].travel_time = 5400 / unit->speed;
    location[slot].move_remainder = 5400 % unit->speed;
}

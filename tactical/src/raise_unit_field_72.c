#include "game.h"

/*
 * @00044870: rolls a random value up to a twentieth of the limit of the kind
 * of the unit in entry `index` (5 * limit / 100), and keeps it in damage_turns
 * if it is higher. A kind with limit 0 is skipped.
 */
void raise_unit_field_72(short index)
{
    struct battle_unit *unit;
    short limit;
    short roll;

    unit = entries[index].source;
    limit = armour_roll_limit[unit->armour_kind];
    if (limit != 0) {
        limit = limit * 5 / 100;
        roll = random_upto(limit);
        if ((unsigned char)unit->damage_turns < roll) {
            unit->damage_turns = roll;
        }
    }
}

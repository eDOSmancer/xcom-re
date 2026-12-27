#include "game.h"

/*
 * @00037f70: for the unit that the entry refers to: energy gains the byte
 * at energy_regen and is capped at max_energy; time_units takes
 * max_time_units. The entry gets bit_6 set and side takes active_side. Returns
 * nothing. The meaning of the fields is not known yet.
 */
void regain_unit_points(struct entry14 *self)
{
    struct battle_unit *unit;

    self->bit_6 = 1;
    self->side = active_side;
    unit = (struct battle_unit *)self->source;
    unit->time_units = unit->max_time_units;
    unit->energy += unit->energy_regen;
    if (unit->energy > unit->max_energy) {
        unit->energy = unit->max_energy;
    }
}

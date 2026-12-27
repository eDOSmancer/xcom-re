#include "game.h"

#define ROLL_LIMIT      50      /* a roll is 0 to 49 */

/*
 * @00038220: for the unit that the entry refers to: when its morale_state is
 * clear and its morale is below ROLL_LIMIT, rolls against morale; a win
 * sets morale_state to 1 or 2 and stops. Otherwise, when the entry's side is
 * clear, counts up the byte at name. Returns nothing.
 */
void roll_unit_state(struct entry14 *self)
{
    struct battle_unit *unit;

    unit = (struct battle_unit *)self->source;
    if (unit->morale_state != 0 || unit->morale >= ROLL_LIMIT) {
        return;
    }
    if (unit->morale < (unsigned short)random_upto(ROLL_LIMIT)) {
        unit->morale_state = random_upto(2) + 1;
        return;
    }
    if (self->side == 0) {
        unit->name[0]++;
    }
}

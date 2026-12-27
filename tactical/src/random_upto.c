#include <stdlib.h>
#include "game.h"

/*
 * @00023bd0: a random number from 0 to max, inclusive. The value is
 * built from rand(), two fields of the record at current_unit, two
 * 16-bit globals and next_random(); the sum is kept in 16 bits and
 * reduced modulo max + 1. A negative max counts as 0.
 */
unsigned short random_upto(short max)
{
    unsigned short roll;

    if (max < 0 || max + 1 == 0) {
        max = 0;
    }
    roll = rand();
    roll = (saved_click_y + 1) * ((saved_click_x + 1)
        * ((current_unit->energy + 1)
        * ((current_unit->time_units + 1) * roll))) + roll;
    roll += next_random(&random_seed);
    return roll % (max + 1);
}
